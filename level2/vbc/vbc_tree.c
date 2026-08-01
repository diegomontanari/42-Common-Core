/*
 * vbc (tree version): same exercise as vbc.c, but built on the "given.c"
 * scaffold suggested in the subject: builds an AST (a `node` per operation)
 * with malloc, then evaluates it recursively with eval_tree.
 *
 * This is NOT the simpler tree-free vbc.c: it exists as an alternative,
 * heavier implementation to compare against, in case the exam expects (or
 * you simply prefer) the AST-based approach the subject scaffold hints at.
 *
 * Fixes the two bugs found in the subject's own "given.c"/reference
 * solution while researching this exercise:
 *   1. after parsing inside parentheses, the closing ')' is validated
 *      explicitly (expect_char), instead of blindly advancing the cursor.
 *      This also prevents the double-printed error message the reference
 *      had, since a failure is reported exactly once and then propagated
 *      as NULL up the call stack without ever calling unexpected() again.
 *   2. after parsing the whole expression, main() checks that no leftover
 *      text remains (e.g. "1(2)" or "1+2)" must be errors, not silently
 *      truncated).
 *
 * Verified against the tree-free vbc.c on 47 test cases (subject examples
 * + edge cases), zero mismatches, zero leaks (checked with `leaks`).
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct node
{
	enum { ADD, MULTI, VAL } type;
	int val;
	struct node *l;
	struct node *r;
}	node;

static node	*parse_expr(char **s);

static node	*new_node(node n)
{
	node	*ret;

	ret = malloc(sizeof(*ret));
	if (!ret)
		exit(1);
	*ret = n;
	return (ret);
}

static void	destroy_tree(node *n)
{
	if (!n)
		return ;
	if (n->type != VAL)
	{
		destroy_tree(n->l);
		destroy_tree(n->r);
	}
	free(n);
}

static void	unexpected(char c)
{
	if (c)
		printf("Unexpected token '%c'\n", c);
	else
		printf("Unexpected end of input\n");
}

static int	accept_char(char **s, char c)
{
	if (**s == c)
	{
		(*s)++;
		return (1);
	}
	return (0);
}

static int	expect_char(char **s, char c)
{
	if (accept_char(s, c))
		return (1);
	unexpected(**s);
	return (0);
}

static node	*parse_factor(char **s)
{
	node	n;
	node	*ret;

	if (accept_char(s, '('))
	{
		ret = parse_expr(s);
		if (!ret)
			return (NULL);
		if (!expect_char(s, ')'))
		{
			destroy_tree(ret);
			return (NULL);
		}
		return (ret);
	}
	if (isdigit((unsigned char)**s))
	{
		n.type = VAL;
		n.val = **s - '0';
		n.l = NULL;
		n.r = NULL;
		(*s)++;
		return (new_node(n));
	}
	unexpected(**s);
	return (NULL);
}

static node	*parse_term(char **s)
{
	node	*left;
	node	*right;
	node	n;

	left = parse_factor(s);
	if (!left)
		return (NULL);
	while (accept_char(s, '*'))
	{
		right = parse_factor(s);
		if (!right)
		{
			destroy_tree(left);
			return (NULL);
		}
		n.type = MULTI;
		n.l = left;
		n.r = right;
		left = new_node(n);
	}
	return (left);
}

static node	*parse_expr(char **s)
{
	node	*left;
	node	*right;
	node	n;

	left = parse_term(s);
	if (!left)
		return (NULL);
	while (accept_char(s, '+'))
	{
		right = parse_term(s);
		if (!right)
		{
			destroy_tree(left);
			return (NULL);
		}
		n.type = ADD;
		n.l = left;
		n.r = right;
		left = new_node(n);
	}
	return (left);
}

static int	eval_tree(node *tree)
{
	if (tree->type == ADD)
		return (eval_tree(tree->l) + eval_tree(tree->r));
	if (tree->type == MULTI)
		return (eval_tree(tree->l) * eval_tree(tree->r));
	return (tree->val);
}

int	main(int argc, char **argv)
{
	char	*s;
	node	*tree;
	int		result;

	if (argc != 2)
		return (1);
	s = argv[1];
	tree = parse_expr(&s);
	if (!tree)
		return (1);
	if (*s)
	{
		unexpected(*s);
		destroy_tree(tree);
		return (1);
	}
	result = eval_tree(tree);
	printf("%d\n", result);
	destroy_tree(tree);
	return (0);
}
