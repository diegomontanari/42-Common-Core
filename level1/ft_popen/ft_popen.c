/*
 * ft_popen — hand-rolled reimplementation of libc's popen().
 *
 * int ft_popen(const char *file, char *const argv[], char type);
 *
 * Launches the executable `file` (with arguments `argv`, passed directly
 * to execvp) in a child process, and returns to the caller a file
 * descriptor connected to that process:
 *   - type == 'r' -> the caller READS the command's output
 *                    (the child writes to stdout)
 *   - type == 'w' -> the caller WRITES the command's input
 *                    (the child reads from stdin)
 *
 * Returns the fd on success, -1 on error or invalid parameters.
 *
 * Typical allowed functions for this exercise: pipe, fork, dup2, close,
 * execvp, exit (+ unistd.h/stdlib.h for the declarations).
 */

#include <unistd.h>
#include <stdlib.h>

int	ft_popen(const char *file, char *const argv[], char type)
{
	int		fd[2];		/* the two pipe ends: fd[0] = read, fd[1] = write */
	pid_t	pid;		/* fork()'s return value: -1 on error, 0 in the child, child's PID in the parent */
	int		read_end;	/* 1 if type == 'r' (parent reads), 0 if type == 'w' (parent writes) */

	/*
	 * Validate the parameters BEFORE opening any resource: if
	 * something is wrong, we can return -1 without having to close
	 * anything (no fd has been opened yet).
	 */
	if (!file || !argv || (type != 'r' && type != 'w'))
		return (-1);

	/*
	 * pipe() creates a pair of connected fds:
	 *   fd[0] = READ end
	 *   fd[1] = WRITE end
	 * (whatever you write to fd[1] you read back from fd[0])
	 */
	if (pipe(fd) == -1)
		return (-1);

	/*
	 * read_end tells us, compactly, which semantics we're using:
	 *   - if type == 'r' (1): the CHILD writes (fd[1]), the PARENT reads (fd[0])
	 *   - if type == 'w' (0): the CHILD reads (fd[0]), the PARENT writes (fd[1])
	 * We use it to avoid duplicating all the logic into two identical
	 * if/else blocks for 'r' and 'w'.
	 */
	read_end = (type == 'r');

	pid = fork();
	if (pid == -1)
	{
		/* fork failed: the pipe is useless, close BOTH ends so we
		 * don't leak fds, then report the error. */
		close(fd[0]);
		close(fd[1]);
		return (-1);
	}

	if (pid == 0)
	{
		/* ----- CHILD PROCESS ----- */

		/*
		 * Connect the correct end of the pipe to the child's
		 * stdin/stdout, so that once it execvp's, the new program
		 * will automatically use the pipe as its standard I/O,
		 * without even knowing it.
		 *
		 * type == 'r' -> the child must WRITE -> dup2(fd[1], STDOUT)
		 * type == 'w' -> the child must READ  -> dup2(fd[0], STDIN)
		 */
		if (dup2(fd[read_end ? 1 : 0],
				read_end ? STDOUT_FILENO : STDIN_FILENO) == -1)
			exit(1);

		/*
		 * Once dup2 is done, the two ORIGINAL pipe fds (fd[0] and
		 * fd[1]) are redundant: the child's stdin/stdout is already
		 * wired up correctly. If we don't close them here, the
		 * program launched by execvp inherits them anyway -> a
		 * silent fd leak that testers always check for.
		 */
		close(fd[0]);
		close(fd[1]);

		/*
		 * execvp replaces the current process image with `file`'s.
		 * If this call returns, it means it FAILED (command not
		 * found, permissions, etc): exit(1) to report it to the
		 * parent via wait/waitpid.
		 */
		execvp(file, argv);
		exit(1);
	}

	/* ----- PARENT PROCESS ----- */

	/*
	 * The parent only keeps the end it actually needs and closes the
	 * other one. If we don't close the unused end, for example in 'r'
	 * mode we would never see EOF once the child finishes writing,
	 * because the parent itself would still be holding the write end
	 * open.
	 */
	close(fd[read_end ? 1 : 0]);

	return (fd[read_end ? 0 : 1]);
}
