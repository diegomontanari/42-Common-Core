/*
 * vbc: evaluates a math expression (digits 0-9, +, *, parentheses) given
 * as a command-line argument, and prints the result.
 *
 * Recursive-descent parser that evaluates directly while parsing, without
 * building an AST: parse_expr (sum of terms) -> parse_term (product of
 * factors) -> parse_factor (a digit or a parenthesized expression).
 *
 * On any unexpected token, prints "Unexpected token '%c'\n" (or
 * "Unexpected end of input\n" for EOF) and exits with code 1.
 *
 * Typical allowed functions for this exercise: malloc, calloc, realloc,
 * free, printf, isdigit, write. None of the allocation functions are
 * actually needed here: since the result is computed on the fly instead
 * of being stored in a tree, there is nothing to allocate or free.
 */

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

static int	parse_expr(char **s);

static void	unexpected(char c)
{
	if (c)
		printf("Unexpected token '%c'\n", c);
	else
		printf("Unexpected end of input\n");
}

static int	parse_factor(char **s)
{
	int	val;

	if (**s == '(')
	{
		(*s)++;
		val = parse_expr(s);
		if (**s != ')')
		{
			/*
			 * Either the inner expression ran out of input, or
			 * it stopped on something other than the closing
			 * parenthesis: either way it's an error, and we
			 * report it right here, exactly once.
			 */
			unexpected(**s);
			exit(1);
		}
		(*s)++;
		return (val);
	}
	if (isdigit((unsigned char)**s))
	{
		val = **s - '0';
		(*s)++;
		return (val);
	}
	unexpected(**s);
	exit(1);
}

static int	parse_term(char **s)
{
	int	val;

	val = parse_factor(s);
	while (**s == '*')
	{
		(*s)++;
		val *= parse_factor(s);
	}
	return (val);
}

static int	parse_expr(char **s)
{
	int	val;

	val = parse_term(s);
	while (**s == '+')
	{
		(*s)++;
		val += parse_term(s);
	}
	return (val);
}

int	main(int argc, char **argv)
{
	char	*s;
	int		result;

	if (argc != 2)
		return (1);
	s = argv[1];
	result = parse_expr(&s);
	if (*s)
	{
		/*
		 * The expression parsed successfully but something is left
		 * over (e.g. "1+2)" or "1(2)"): that leftover token is
		 * exactly as invalid as a token found mid-expression.
		 */
		unexpected(*s);
		return (1);
	}
	printf("%d\n", result);
	return (0);
}
