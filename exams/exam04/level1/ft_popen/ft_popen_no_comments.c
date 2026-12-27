#include <unistd.h>
#include <stdlib.h>

int	ft_popen(const char *file, char *const argv[], char type)
{
	int		fd[2];
	pid_t	pid;
	int		read_end;

	if (!file || !argv || (type != 'r' && type != 'w'))
		return (-1);

	if (pipe(fd) == -1)
		return (-1);

	read_end = (type == 'r');

	pid = fork();
	if (pid == -1)
	{
		close(fd[0]);
		close(fd[1]);
		return (-1);
	}

	if (pid == 0)
	{
		if (dup2(fd[read_end ? 1 : 0],
				read_end ? STDOUT_FILENO : STDIN_FILENO) == -1)
			exit(1);

		close(fd[0]);
		close(fd[1]);

		execvp(file, argv);
		exit(1);
	}

	close(fd[read_end ? 1 : 0]);

	return (fd[read_end ? 0 : 1]);
}
