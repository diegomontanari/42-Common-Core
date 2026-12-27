/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmontana <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 16:53:49 by dmontana          #+#    #+#             */
/*   Updated: 2025/09/25 16:53:52 by dmontana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ack_utils.h"
#include "minitalk.h"

/*
One char is made of 8 bits.
---
if -> Se il bit alla posizione 'bit' è 1 manda (kill) SIGUSR1
al processo con PID 'pid'
else -> manda (kill) SIGUSR2 al processo con PID 'pid'
---
Waits 100 microseconds between each signal to ensure correct delivery
(if i ued sleep() but I don't since I'm using an ack system,
so waiting is useless).

-> int usleep(useconds_t microseconds) -> definita in <unistd.h>
serve a introdurre ritardi controllati in programmi che gestiscono segnali,
thread, I/O o comunicazione fra processi per lasciare il tempo al sistema
operativo di processare altri eventi.

-> The choice of 0x01 (1 in exadecimal) is just a matter of
readability and convention.
*/

int	ft_send_bits(int pid, char i)
{
	int	bit;
	int	sent;

	bit = 0;
	while (bit < 8)
	{
		if ((i & (0x01 << bit)) != 0)
			sent = kill(pid, SIGUSR1);
		else
			sent = kill(pid, SIGUSR2);
		if (sent == -1 || !wait_for_ack())
			return (0);
		bit++;
	}
	return (1);
}

/*
Reads the PID, accepting only digits. kill() with 0 or a negative PID would
send the signal to whole groups of processes, so those are refused.
Returns 0 if the PID is not valid.
*/
static int	ft_read_pid(char *str)
{
	int	i;

	i = 0;
	while (ft_isdigit(str[i]))
		i++;
	if (i == 0 || i > 9 || str[i] != '\0')
		return (0);
	return (ft_atoi(str));
}

static int	ft_fail(char *msg)
{
	ft_printf("\033[91mError: %s\033[0m\n", msg);
	ft_printf("\033[33mTry: ./client <PID> <MESSAGE>\033[0m\n");
	return (1);
}

/*
Entry point for the client program.
Expects two arguments: the server PID and the message to send.
Converts the PID from string to integer,
	then sends each character of the message
to the server by calling ft_send_bits. Sends a newline character at the end.
If the arguments are incorrect, prints an error message and usage instructions.
 */
int	main(int argc, char **argv)
{
	int	pid;
	int	i;

	if (argc != 3)
		return (ft_fail("wrong format."));
	pid = ft_read_pid(argv[1]);
	if (pid == 0)
		return (ft_fail("invalid PID."));
	install_ack_handler();
	i = 0;
	while (argv[2][i] != '\0')
	{
		if (!ft_send_bits(pid, argv[2][i]))
			return (ft_fail("the server is not answering."));
		i++;
	}
	if (!ft_send_bits(pid, '\n'))
		return (ft_fail("the server is not answering."));
	return (0);
}
