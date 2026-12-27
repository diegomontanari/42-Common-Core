/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pscarcin <pscarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/23 18:32:03 by pscarcin          #+#    #+#             */
/*   Updated: 2026/07/23 18:32:04 by pscarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** Handles the `pwd` built-in command by printing the current
** working directory to standard output.
** 1. Use `getcwd(NULL, 0)` to dynamically allocate and retrieve
**    the absolute path of the current directory.
** 2. If `getcwd` returns NULL (the directory was deleted), print
**    an error message and return 1, without leaving the shell.
** 3. Print the current directory path followed by a newline.
** 4. Free the memory allocated by `getcwd`.
** 5. Return 0 to indicate successful execution.
*/
int	handle_pwd(void)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (cwd == NULL)
	{
		print_error("pwd");
		return (1);
	}
	ft_printf("%s\n", cwd);
	free(cwd);
	return (0);
}

/*
** Saves the current directory in `buf` (PATH_MAX bytes). When it
** no longer exists, falls back to PWD, so that `cd` can still
** leave a deleted directory.
*/
void	save_current_dir(t_shell *shell, char *buf)
{
	char	*pwd;

	if (getcwd(buf, PATH_MAX))
		return ;
	buf[0] = '\0';
	pwd = get_env_value(shell->env, "PWD");
	if (pwd)
		ft_strlcpy(buf, pwd, PATH_MAX);
}
