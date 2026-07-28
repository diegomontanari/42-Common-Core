/*
 * ft_popen — reimplementazione "a mano" della popen() della libc.
 *
 * int ft_popen(const char *file, char *const argv[], char type);
 *
 * Lancia l'eseguibile `file` (con argomenti `argv`, passati direttamente
 * a execvp) in un processo figlio, e restituisce al chiamante un file
 * descriptor collegato a quel processo:
 *   - type == 'r' -> il chiamante LEGGE l'output del comando
 *                    (il figlio scrive su stdout)
 *   - type == 'w' -> il chiamante SCRIVE l'input del comando
 *                    (il figlio legge da stdin)
 *
 * Ritorna il fd in caso di successo, -1 in caso di errore o parametri
 * invalidi.
 *
 * Allowed functions tipiche per questo esercizio: pipe, fork, dup2,
 * close, execvp, exit (+ unistd.h/stdlib.h per le dichiarazioni).
 */

#include <unistd.h>
#include <stdlib.h>

int	ft_popen(const char *file, char *const argv[], char type)
{
	int		fd[2];
	pid_t	pid;
	int		read_end;

	/*
	 * Validazione dei parametri PRIMA di aprire qualsiasi risorsa:
	 * se qualcosa non va, possiamo ritornare -1 senza dover chiudere
	 * niente (nessun fd è ancora stato aperto).
	 */
	if (!file || !argv || (type != 'r' && type != 'w'))
		return (-1);

	/*
	 * pipe() crea una coppia di fd collegati:
	 *   fd[0] = estremità di LETTURA
	 *   fd[1] = estremità di SCRITTURA
	 * (quello che scrivi in fd[1] lo leggi da fd[0])
	 */
	if (pipe(fd) == -1)
		return (-1);

	/*
	 * read_end ci dice, in modo compatto, quale semantica stiamo usando:
	 *   - se type == 'r' (1): il FIGLIO scrive (fd[1]), il PADRE legge (fd[0])
	 *   - se type == 'w' (0): il FIGLIO legge (fd[0]), il PADRE scrive (fd[1])
	 * Lo usiamo per evitare di duplicare tutta la logica in due blocchi
	 * if/else identici per 'r' e 'w'.
	 */
	read_end = (type == 'r');

	pid = fork();
	if (pid == -1)
	{
		/* fork fallita: la pipe è inutile, chiudiamo ENTRAMBI i lati
		 * per non lasciare fd leak, poi segnaliamo l'errore. */
		close(fd[0]);
		close(fd[1]);
		return (-1);
	}

	if (pid == 0)
	{
		/* ----- PROCESSO FIGLIO ----- */

		/*
		 * Colleghiamo l'estremità giusta della pipe allo stdin/stdout
		 * del figlio, così quando poi farà execvp, il nuovo programma
		 * userà automaticamente la pipe come se fosse la sua I/O
		 * standard, senza saperlo nemmeno.
		 *
		 * type == 'r' -> il figlio deve SCRIVERE  -> dup2(fd[1], STDOUT)
		 * type == 'w' -> il figlio deve LEGGERE   -> dup2(fd[0], STDIN)
		 */
		if (dup2(fd[read_end ? 1 : 0],
				read_end ? STDOUT_FILENO : STDIN_FILENO) == -1)
			exit(1);

		/*
		 * Una volta fatto dup2, i due fd ORIGINALI della pipe (fd[0]
		 * e fd[1]) sono ridondanti: lo stdin/stdout del figlio è già
		 * collegato correttamente. Se non li chiudiamo qui, il
		 * programma lanciato da execvp li eredita comunque -> fd leak
		 * silenzioso che i tester controllano sempre.
		 */
		close(fd[0]);
		close(fd[1]);

		/*
		 * execvp sostituisce l'immagine del processo corrente con
		 * quella di `file`. Se questa chiamata ritorna, vuol dire che
		 * è FALLITA (comando non trovato, permessi, ecc): usciamo
		 * con exit(1) per segnalarlo al padre tramite wait/waitpid.
		 */
		execvp(file, argv);
		exit(1);
	}

	/* ----- PROCESSO PADRE ----- */

	/*
	 * Il padre tiene solo l'estremità che gli serve davvero e chiude
	 * l'altra. Se non chiudiamo il lato inutilizzato, per esempio in
	 * modalità 'r' non vedremmo mai EOF quando il figlio finisce di
	 * scrivere, perché il padre stesso terrebbe aperta anche
	 * l'estremità di scrittura.
	 */
	close(fd[read_end ? 1 : 0]);

	return (fd[read_end ? 0 : 1]);
}
