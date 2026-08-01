/*
 * argo: parses a minimal JSON subject (numbers, strings, maps) from a FILE
 * stream into an in-memory tree (the `json` struct below), then serializes
 * it back out. Self-contained on purpose (single argo.c, no header split),
 * matching the subject's "Expected files: argo.c".
 *
 * int argo(json *dst, FILE *stream);
 *
 * Returns 1 on success, -1 on failure. On failure prints exactly one of:
 *   "unexpected token '%c'\n"   (a syntactically wrong character was found)
 *   "unexpected end of input\n" (the stream ran out before parsing was done)
 *
 * Only numbers, strings and maps are handled (no arrays, no booleans/null,
 * no \n \u escapes: only \" and \\ are unescaped). Spaces are not skipped,
 * they are treated like any other unexpected token.
 *
 * Allowed functions for this exercise: getc, ungetc, printf, malloc, calloc,
 * realloc, free, isdigit, fscanf, write. Note `exit` is NOT allowed here
 * (unlike vbc), so every malloc/realloc failure must unwind cleanly instead
 * of bailing out: argo() always frees whatever IT allocated before
 * propagating -1, and only leaves already-committed data (already counted
 * in a map's `size`) for the caller's eventual free_json() to release.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct	json
{
	enum
	{
		MAP,
		INTEGER,
		STRING
	}	type;
	union
	{
		struct
		{
			struct pair	*data;
			size_t		size;
		}	map;
		int		integer;
		char	*string;
	};
}	json;

typedef struct	pair
{
	char	*key;
	json	value;
}	pair;

static int	argo(json *dst, FILE *stream);

static int	peek(FILE *stream)
{
	int	c;

	c = getc(stream);
	ungetc(c, stream);
	return (c);
}

static void	unexpected(FILE *stream)
{
	int	c;

	c = peek(stream);
	if (c != EOF)
		printf("unexpected token '%c'\n", c);
	else
		printf("unexpected end of input\n");
}

static int	accept_char(FILE *stream, char c)
{
	if (peek(stream) == c)
	{
		(void)getc(stream);
		return (1);
	}
	return (0);
}

static int	expect_char(FILE *stream, char c)
{
	if (accept_char(stream, c))
		return (1);
	unexpected(stream);
	return (0);
}

static void	free_json(json j)
{
	size_t	i;

	if (j.type == MAP)
	{
		i = 0;
		while (i < j.map.size)
		{
			free(j.map.data[i].key);
			free_json(j.map.data[i].value);
			i++;
		}
		free(j.map.data);
	}
	else if (j.type == STRING)
		free(j.string);
}

static void	serialize(json j)
{
	size_t	i;

	if (j.type == INTEGER)
		printf("%d", j.integer);
	else if (j.type == STRING)
	{
		putchar('"');
		for (i = 0; j.string[i]; i++)
		{
			if (j.string[i] == '\\' || j.string[i] == '"')
				putchar('\\');
			putchar(j.string[i]);
		}
		putchar('"');
	}
	else
	{
		putchar('{');
		for (i = 0; i < j.map.size; i++)
		{
			if (i != 0)
				putchar(',');
			serialize((json){.type = STRING, .string = j.map.data[i].key});
			putchar(':');
			serialize(j.map.data[i].value);
		}
		putchar('}');
	}
}

/*
 * Reads a JSON string, from the opening '"' to the matching closing '"'.
 * Grows the buffer dynamically (no fixed-size cap, unlike most reference
 * solutions found online that calloc(4096, 1) and can overflow past it).
 * Only \" and \\ are meaningfully "escaped": the char right after a
 * backslash is stored as-is (the subject says other escapes like \n or \u
 * don't need special handling, so we don't try to interpret them).
 */
static char	*get_string(FILE *stream)
{
	char	*buf;
	char	*tmp;
	size_t	len;
	size_t	cap;
	int		c;

	if (!expect_char(stream, '"'))
		return (NULL);
	buf = NULL;
	len = 0;
	cap = 0;
	while ((c = getc(stream)) != '"')
	{
		if (c == EOF)
		{
			unexpected(stream);
			free(buf);
			return (NULL);
		}
		if (c == '\\')
		{
			c = getc(stream);
			if (c == EOF)
			{
				unexpected(stream);
				free(buf);
				return (NULL);
			}
		}
		if (len + 1 >= cap)
		{
			cap = (cap == 0) ? 16 : cap * 2;
			tmp = realloc(buf, cap);
			if (!tmp)
			{
				free(buf);
				return (NULL);
			}
			buf = tmp;
		}
		buf[len++] = (char)c;
	}
	tmp = realloc(buf, len + 1);
	if (!tmp)
	{
		free(buf);
		return (NULL);
	}
	buf = tmp;
	buf[len] = '\0';
	return (buf);
}

static int	parse_string(json *dst, FILE *stream)
{
	char	*s;

	s = get_string(stream);
	if (!s)
		return (-1);
	dst->type = STRING;
	dst->string = s;
	return (1);
}

static int	parse_integer(json *dst, FILE *stream)
{
	int	n;

	if (fscanf(stream, "%d", &n) != 1)
	{
		unexpected(stream);
		return (-1);
	}
	dst->type = INTEGER;
	dst->integer = n;
	return (1);
}

/*
 * Parses `{ "key": value, ... }`. On any error, frees exactly what THIS
 * call allocated on its own (the current pair's key, if it was already
 * read) and returns -1: pairs that were already fully committed (counted
 * in dst->map.size) are left for the caller's free_json() to clean up.
 */
static int	parse_map(json *dst, FILE *stream)
{
	pair	*tmp;
	char	*key;

	dst->type = MAP;
	dst->map.data = NULL;
	dst->map.size = 0;
	if (!expect_char(stream, '{'))
		return (-1);
	if (accept_char(stream, '}'))
		return (1);
	while (1)
	{
		if (peek(stream) != '"')
		{
			unexpected(stream);
			return (-1);
		}
		key = get_string(stream);
		if (!key)
			return (-1);
		if (!expect_char(stream, ':'))
		{
			free(key);
			return (-1);
		}
		tmp = realloc(dst->map.data, sizeof(pair) * (dst->map.size + 1));
		if (!tmp)
		{
			free(key);
			return (-1);
		}
		dst->map.data = tmp;
		dst->map.data[dst->map.size].key = key;
		if (argo(&dst->map.data[dst->map.size].value, stream) != 1)
		{
			/*
			 * argo() always leaves *value with a defined type
			 * (MAP with a consistent, if partial, map.data/size,
			 * or the safe INTEGER default) before it can fail, so
			 * free_json() here safely unwinds any nested map this
			 * failed value had already started building.
			 */
			free_json(dst->map.data[dst->map.size].value);
			free(key);
			return (-1);
		}
		dst->map.size++;
		if (accept_char(stream, ','))
			continue ;
		if (expect_char(stream, '}'))
			return (1);
		return (-1);
	}
}

static int	argo(json *dst, FILE *stream)
{
	int	c;

	/*
	 * Give dst a defined type before we know if parsing will succeed:
	 * if we fail immediately (e.g. empty input), the caller still calls
	 * free_json(*dst) on it. INTEGER is a safe no-op default for
	 * free_json. The given.c scaffold's main() skips this and reads an
	 * uninitialized json on early failure, which is undefined behavior.
	 */
	dst->type = INTEGER;
	c = peek(stream);
	if (c == '"')
		return (parse_string(dst, stream));
	if (c == '{')
		return (parse_map(dst, stream));
	if (isdigit(c) || c == '-')
		return (parse_integer(dst, stream));
	unexpected(stream);
	return (-1);
}

int	main(int argc, char **argv)
{
	FILE	*stream;
	json	file;

	if (argc != 2)
		return (1);
	stream = fopen(argv[1], "r");
	if (!stream)
		return (1);
	if (argo(&file, stream) != 1)
	{
		free_json(file);
		fclose(stream);
		return (1);
	}
	serialize(file);
	printf("\n");
	free_json(file);
	fclose(stream);
	return (0);
}
