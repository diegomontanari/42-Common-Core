/*
 * sandbox: runs f() in a child process and judges whether it's "nice"
 * (exits with code 0, on its own, within `timeout` seconds) or "bad"
 * (killed/stopped by a signal, exits with a nonzero code, or times out).
 *
 * int sandbox(void (*f)(void), unsigned int timeout, bool verbose);
 *
 * Returns 1 (nice), 0 (bad) or -1 (an error in sandbox itself, not in f).
 * Never leaves a zombie behind: every path that forks also reaps.
 *
 * The timeout is enforced with alarm() + a SIGALRM handler that does
 * nothing but interrupt the blocking waitpid() with EINTR. sa_flags is
 * left at 0 (no SA_RESTART) on purpose: if SA_RESTART were set, the
 * kernel would silently resume waitpid() after the signal instead of
 * letting it return -1/EINTR, and the timeout would never be observed.
 */

#include <stdbool.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

static void	alarm_handler(int sig)
{
	(void)sig;
}

static int	report(bool verbose, int status)
{
	if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
	{
		if (verbose)
			printf("Nice function!\n");
		return (1);
	}
	if (WIFEXITED(status))
	{
		if (verbose)
			printf("Bad function: exited with code %d\n", WEXITSTATUS(status));
		return (0);
	}
	if (verbose)
		printf("Bad function: %s\n", strsignal(WTERMSIG(status)));
	return (0);
}

static int	report_timeout(pid_t pid, unsigned int timeout, bool verbose)
{
	kill(pid, SIGKILL);
	waitpid(pid, NULL, 0);
	if (verbose)
		printf("Bad function: timed out after %u seconds\n", timeout);
	return (0);
}

int	sandbox(void (*f)(void), unsigned int timeout, bool verbose)
{
	struct sigaction	sa;
	struct sigaction	old_sa;
	pid_t				pid;
	int					status;
	int					wait_ret;

	if (!f)
		return (-1);
	sa.sa_handler = alarm_handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGALRM, &sa, &old_sa) == -1)
		return (-1);
	pid = fork();
	if (pid == -1)
	{
		sigaction(SIGALRM, &old_sa, NULL);
		return (-1);
	}
	if (pid == 0)
	{
		f();
		exit(0);
	}
	/*
	 * timeout == 0 is a special case: alarm(0) means "cancel any pending
	 * alarm", not "fire immediately" (that's what POSIX says alarm(0)
	 * does). Calling alarm(0) here would leave f() free to run forever
	 * with no timeout at all. A single WNOHANG check right after fork()
	 * gives f() no time to run: if it hasn't already finished, it's
	 * treated as a timeout instead of blocking sandbox() indefinitely.
	 */
	if (timeout == 0)
	{
		wait_ret = waitpid(pid, &status, WNOHANG);
		sigaction(SIGALRM, &old_sa, NULL);
		if (wait_ret == 0)
			return (report_timeout(pid, timeout, verbose));
		if (wait_ret == -1)
		{
			kill(pid, SIGKILL);
			waitpid(pid, NULL, 0);
			return (-1);
		}
		return (report(verbose, status));
	}
	else
	{
		alarm(timeout);
		if (waitpid(pid, &status, 0) == -1)
		{
			alarm(0);
			sigaction(SIGALRM, &old_sa, NULL);
			if (errno == EINTR)
				return (report_timeout(pid, timeout, verbose));
			return (-1);
		}
		alarm(0);
	}
	sigaction(SIGALRM, &old_sa, NULL);
	return (report(verbose, status));
}
