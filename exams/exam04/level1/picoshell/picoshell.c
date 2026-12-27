/*
 * picoshell: runs a pipeline of N commands, connecting each one's output
 * to the next one's input, like `cmd1 | cmd2 | cmd3`.
 *
 * int picoshell(char **cmds[]);
 *
 * `cmds` is a NULL-terminated array of argv-style arrays (each one directly
 * usable as the second argument of execvp). Needs one pipe per connection
 * (N - 1 pipes for N commands) and one fork per command.
 *
 * Returns 1 if any error occurs (closing all open fds first), otherwise
 * waits for every child process and returns 0.
 *
 * Typical allowed functions for this exercise: close, fork, wait, exit,
 * execvp, dup2, pipe.
 */

#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

static void	wait_all(void)
{
	while (wait(NULL) > 0)
		;
}

int	picoshell(char **cmds[])
{
	int		fd[2];
	pid_t	pid;
	int		prev_read;
	int		i;

	/* an empty pipeline (no commands at all) has nothing to run */
	if (!cmds || !cmds[0])
		return (1);
	prev_read = -1;
	i = 0;
	while (cmds[i])
	{
		/*
		 * A pipe is only needed between this command and the next
		 * one, so we skip pipe() entirely for the last command.
		 */
		if (cmds[i + 1] && pipe(fd) == -1)
		{
			if (prev_read != -1)
				close(prev_read);
			wait_all();
			return (1);
		}
		pid = fork();
		if (pid == -1)
		{
			/*
			 * fork failed: close whatever we just opened, plus
			 * the read end inherited from the previous command,
			 * then wait for the children already launched so we
			 * don't leave zombies behind.
			 */
			if (cmds[i + 1])
			{
				close(fd[0]);
				close(fd[1]);
			}
			if (prev_read != -1)
				close(prev_read);
			wait_all();
			return (1);
		}
		if (pid == 0)
		{
			/* ----- CHILD PROCESS ----- */

			/*
			 * If this isn't the first command, wire its stdin to
			 * the read end of the previous pipe.
			 */
			if (prev_read != -1 && dup2(prev_read, STDIN_FILENO) == -1)
				exit(1);
			if (prev_read != -1)
				close(prev_read);

			/*
			 * If this isn't the last command, wire its stdout to
			 * the write end of the pipe we just created.
			 */
			if (cmds[i + 1])
			{
				if (dup2(fd[1], STDOUT_FILENO) == -1)
					exit(1);
				close(fd[0]);
				close(fd[1]);
			}
			execvp(cmds[i][0], cmds[i]);
			exit(1);
		}

		/* ----- PARENT PROCESS ----- */

		/*
		 * The parent never needs the previous pipe's read end once
		 * the child that uses it has been forked.
		 */
		if (prev_read != -1)
			close(prev_read);
		if (cmds[i + 1])
		{
			/*
			 * The parent never writes to this pipe either, only
			 * the child does: close the write end and keep the
			 * read end around for the next iteration.
			 */
			close(fd[1]);
			prev_read = fd[0];
		}
		i++;
	}
	wait_all();
	return (0);
}
