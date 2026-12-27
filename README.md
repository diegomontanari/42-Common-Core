<p align="center"><img src="img/map.svg" width="100%" alt="Map of the 42 Common Core: seven rings, from libft in the centre to ft_transcendence outside"></p>

# 42 Common Core

**Everything I built at 42 Roma, in one place.** Each project lives in its own repository: this page is the map.

[What is 42](#what-is-42) · [Projects](#projects) · [By topic](#by-topic) · [Try one](#try-one)

## What is 42

A programming school with **no teachers, no lectures and no tuition fees**, born in Paris in 2013 and now an international network. I study at the Rome campus.

- **You get in by surviving the Piscine**, four weeks of C from morning to night.
- **You learn by building.** Each project gives you a goal and some rules, and the rest is up to you.
- **Other students grade you.** You explain your code line by line to someone who can fail you.
- **Exams are on a school computer**, with no internet and no notes.

The **Common Core** is the main path. It is made of circles, and a circle opens only when the one before it is complete.

## Projects

<table>
<tr>
<td width="25%" align="center"><a href="https://github.com/diegomontanari/42-Push_swap"><img src="img/push_swap.webp" width="100%" alt="push_swap sorting numbers"></a><br><b>push_swap</b></td>
<td width="25%" align="center"><a href="https://github.com/diegomontanari/42-fractol"><img src="img/fractol.webp" width="100%" alt="A Julia fractal"></a><br><b>fract-ol</b></td>
<td width="25%" align="center"><a href="https://github.com/diegomontanari/42-miniRT"><img src="img/minirt.webp" width="100%" alt="A scene drawn by miniRT"></a><br><b>miniRT</b></td>
<td width="25%" align="center"><a href="https://github.com/diegomontanari/42-philosophers"><img src="img/philosophers.svg" width="100%" alt="The turns of five philosophers"></a><br><b>philosophers</b></td>
</tr>
</table>

### Circle 0: Where everyone starts

| Project | What it is | Topic |
|:--|:--|:--|
| **[libft](https://github.com/diegomontanari/42-libft)** | The C standard functions, rewritten one by one. Every later project builds on it. | Foundations |

### Circle 1: First tools

| Project | What it is | Topic |
|:--|:--|:--|
| **[ft_printf](https://github.com/diegomontanari/42-ft_printf)** | `printf` from scratch, with a variable number of arguments. | Foundations |
| **[get_next_line](https://github.com/diegomontanari/42-get_next_line)** | Reads a file one line at a time, whatever the buffer size. | Foundations |
| **[Born2beRoot](https://github.com/diegomontanari/42-Born2beRoot)** | A Linux server set up by hand in a virtual machine. | Systems |

### Circle 2: First real programs

| Project | What it is | Topic |
|:--|:--|:--|
| **[push_swap](https://github.com/diegomontanari/42-Push_swap)** | Sorts numbers with two stacks and as few moves as possible. | Algorithms |
| **[fract-ol](https://github.com/diegomontanari/42-fractol)** | Draws fractals you can zoom into. [Article](https://diegomontanari.com/2026/08/01/viaggio-nellipnotico-mondo-dei-frattali-fract-ol-scuola-42/) | Algorithms |
| **[minitalk](https://github.com/diegomontanari/42-minitalk)** | Two programs that talk using only two Unix signals. [Article](https://diegomontanari.com/2025/09/28/segnali-unix-il-cuore-della-comunicazione-tra-processi-minitalk-42/) | Systems |

### Circle 3: Processes and threads

| Project | What it is | Topic |
|:--|:--|:--|
| **[philosophers](https://github.com/diegomontanari/42-philosophers)** | Five philosophers, five forks, no deadlock and no data race. [Article](https://diegomontanari.com/2026/03/21/il-problema-dei-filosofi-a-cena-una-sfida-di-programmazione-concorrente/) | Systems |
| **[minishell](https://github.com/diegomontanari/42-minishell)** | A working shell: pipes, redirections, variables, signals. Built with pscarcin. | Systems |

### Circle 4: Networks, graphics, C++

| Project | What it is | Topic |
|:--|:--|:--|
| **[NetPractice](https://github.com/diegomontanari/42-NetPractice)** | Ten broken networks to fix by hand. [Article](https://diegomontanari.com/2026/09/06/sai-davvero-come-funziona-internet-net-practice-42/) | Systems |
| **[miniRT](https://github.com/diegomontanari/42-miniRT)** | A ray tracer: spheres, planes, cylinders, light and shadow. **In progress.** | Algorithms |
| **[C++ 00 to 04](https://github.com/diegomontanari/42-CPP)** | From classes to polymorphism. | Foundations |
| **Inception** | A small web infrastructure in Docker containers. Done, code not published. | Systems |

### Circles 5 and 6: What comes next

| Project | What it is | Topic |
|:--|:--|:--|
| **webserv** | An HTTP server in C++. | Systems |
| **C++ 05 to 09** | Exceptions, templates and the STL. | Foundations |
| **ft_transcendence** | The final project, a full web application. | Systems |

## By topic

| | |
|:--|:--|
| **Foundations: C and C++** | [libft](https://github.com/diegomontanari/42-libft) · [ft_printf](https://github.com/diegomontanari/42-ft_printf) · [get_next_line](https://github.com/diegomontanari/42-get_next_line) · [C++ 00 to 04](https://github.com/diegomontanari/42-CPP) |
| **Algorithms and graphics** | [push_swap](https://github.com/diegomontanari/42-Push_swap) · [fract-ol](https://github.com/diegomontanari/42-fractol) · [miniRT](https://github.com/diegomontanari/42-miniRT) |
| **Systems and networks** | [Born2beRoot](https://github.com/diegomontanari/42-Born2beRoot) · [minitalk](https://github.com/diegomontanari/42-minitalk) · [philosophers](https://github.com/diegomontanari/42-philosophers) · [minishell](https://github.com/diegomontanari/42-minishell) · [NetPractice](https://github.com/diegomontanari/42-NetPractice) |

## Try one

Most projects build with `make`, on Linux:

```sh
git clone https://github.com/diegomontanari/42-Push_swap
cd 42-Push_swap && make
./push_swap 5 2 4 1 3
```

The output is the list of moves that sorts the numbers.

---

Articles are in Italian. More about me on [my profile](https://github.com/diegomontanari) and on [diegomontanari.com](https://diegomontanari.com/).
