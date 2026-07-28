# 42-exam04

Preparazione per l'exam rank 04 della 42. Questo repo raccoglie i sorgenti
scritti durante la preparazione e gli appunti sulla struttura dell'esame e
sull'ordine consigliato per affrontare gli esercizi.

## Struttura dell'esame

L'exam rank 04 è organizzato su due livelli:

- **Livello 1**: `ft_popen`, `picoshell`, `sandbox`
- **Livello 2**: `vbc`, `argo`

I due livelli sono legati a due famiglie di concetti diverse: processi, pipe
e segnali per il livello 1; parsing ricorsivo per il livello 2. Gli esercizi
di livello 1 sono la base concettuale su cui si costruiscono eventuali
esercizi affini nel ramo processi/pipe/segnali, mentre `vbc` e `argo` sono
una coppia a parte (parsing), indipendente dal resto. Per le regole esatte
su come i livelli contano ai fini del voto, fai riferimento al regolamento
ufficiale dell'exam su intra, non a queste note.

## Cosa fare in ciascun esercizio

### Livello 1

- **`ft_popen`** — `int ft_popen(const char *file, char *const argv[], char type)`
  Reimplementazione a mano della `popen()` della libc: lancia `file` con
  `execvp`, e restituisce un fd collegato al suo stdout (`type == 'r'`) o al
  suo stdin (`type == 'w'`). Un solo `fork` + una sola `pipe`.

- **`picoshell`** — `int picoshell(char **cmds[])`
  Esegue una pipeline di N comandi (tipo `cmd1 | cmd2 | cmd3`), collegando
  l'output di ognuno all'input del successivo. Serve una `pipe` per ogni
  collegamento e un `fork` per ogni comando; il padre chiude tutto e fa
  `wait` su tutti i figli prima di ritornare.

- **`sandbox`** — `int sandbox(void (*f)(void), unsigned int timeout, bool verbose)`
  Esegue la funzione `f` in un processo figlio isolato e ne valuta il
  comportamento: se termina/viene stoppata da un segnale, se esce con un
  codice diverso da 0, o se va in timeout, la funzione è "bad" (0),
  altrimenti "nice" (1). Usa `fork`, `alarm`/`sigaction` per il timeout e
  `waitpid` per raccogliere l'esito, senza mai lasciare processi zombie.

### Livello 2

- **`vbc`** — programma che valuta un'espressione matematica (`+`, `*`,
  parentesi, cifre singole) passata come argomento da riga di comando.
  Parser ricorsivo discendente: `expr` (somma di `term`) → `term` (prodotto
  di `factor`) → `factor` (una cifra o `(expr)` tra parentesi). Gli errori di
  sintassi vanno stampati nel formato richiesto ed uscire con codice 1.

- **`argo`** — `int argo(json *dst, FILE *stream)`, parser JSON minimale
  (numeri interi, stringhe con escape di `\"` e `\\`, mappe) che costruisce
  un AST e lo ristampa identico all'input. Stesso pattern di `vbc`
  (recursive descent), ma letto carattere per carattere da uno stream con
  `getc`/`ungetc`, con gestione della memoria dinamica per l'AST.

## Da dove iniziare — appunti sulla difficoltà relativa

**`ft_popen`**
È il più semplice concettualmente: una sola pipe, un solo fork. Buona base.

**`picoshell`**
È concettualmente `ft_popen` ripetuto N volte incatenato: più complesso da
gestire per via del numero di fd da chiudere correttamente (qui si perde la
maggior parte dei punti se lasci fd aperti).

**`sandbox`**
È il più "isolato" concettualmente (niente pipe, ma introduce
segnali/alarm/waitpid che ti servono comunque per gli altri due sotto il
cofano).

> **Consiglio**: comincia da `ft_popen`. È il mattone di base (fork + pipe +
> dup2 + execvp) e una volta capito bene quello, `picoshell` è praticamente
> "`ft_popen` ripetuto in loop" e `sandbox` ti aggiunge solo la parte
> wait/segnali che è comunque utile sapere per entrambi.

**`vbc`**
È l'esercizio più "algoritmico" della lista, niente processi o pipe, solo
parsing e ricorsione.

**`argo`**
È concettualmente `vbc` ma con un token set più ricco (stringhe, escape,
struttura chiave-valore) e con gestione della memoria (AST dinamico) invece
di semplice calcolo.

> **Riassumendo la coppia**: `vbc` e `argo` sono entrambi parser ricorsivi
> discendenti, stesso pattern mentale, solo grammatica diversa. Se prendi
> bene `vbc` (più semplice, solo numeri/operatori), `argo` diventa "`vbc` +
> stringhe + struct dinamiche".

## Stato di avanzamento

- [x] `ft_popen` — implementato e testato (fd leak, casi limite, comando
      inesistente, parametri invalidi)
- [ ] `picoshell`
- [ ] `sandbox`
- [ ] `vbc`
- [ ] `argo`
