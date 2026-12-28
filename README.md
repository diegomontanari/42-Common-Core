<p align="center"><img src="img/map.svg" width="100%" alt="Map of the 42 Common Core: seven rings, from libft in the centre to ft_transcendence outside"></p>

# 42 Common Core

**Everything I built at 42 Roma, in one place.** Each project has its own folder: this page is the map.

[What is 42](#what-is-42) · [Projects](#projects) · [Exams](#exams) · [By topic](#by-topic) · [Try one](#try-one)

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
<td width="25%" align="center"><a href="push_swap"><img src="img/push_swap.webp" width="100%" alt="push_swap sorting numbers"></a><br><b>push_swap</b></td>
<td width="25%" align="center"><a href="fract-ol"><img src="img/fractol.webp" width="100%" alt="A Julia fractal"></a><br><b>fract-ol</b></td>
<td width="25%" align="center"><a href="https://github.com/diegomontanari-42/42-miniRT"><img src="img/minirt.webp" width="100%" alt="A scene drawn by miniRT"></a><br><b>miniRT</b></td>
<td width="25%" align="center"><a href="philosophers"><img src="img/philosophers.svg" width="100%" alt="The turns of five philosophers"></a><br><b>philosophers</b></td>
</tr>
</table>

<table>
<tr><th align="left">Circle</th><th align="left">Project</th><th align="left">What it is</th><th align="left">Topic</th></tr>
<tr><td rowspan="1" valign="top" width="20%"><b>Circle 0</b><br>Where everyone starts</td><td><a href="libft"><b>libft</b></a></td><td>The C standard functions, rewritten one by one. Every later project builds on it.</td><td>Foundations</td></tr>
<tr><td rowspan="3" valign="top" width="20%"><b>Circle 1</b><br>First tools</td><td><a href="ft_printf"><b>ft_printf</b></a></td><td><code>printf</code> from scratch, with a variable number of arguments.</td><td>Foundations</td></tr>
<tr><td><a href="get_next_line"><b>get_next_line</b></a></td><td>Reads a file one line at a time, whatever the buffer size.</td><td>Foundations</td></tr>
<tr><td><a href="born2beroot"><b>Born2beRoot</b></a></td><td>A Linux server set up by hand in a virtual machine.</td><td>Systems</td></tr>
<tr><td rowspan="3" valign="top" width="20%"><b>Circle 2</b><br>First real programs</td><td><a href="push_swap"><b>push_swap</b></a></td><td>Sorts numbers with two stacks and as few moves as possible.</td><td>Algorithms</td></tr>
<tr><td><a href="fract-ol"><b>fract-ol</b></a></td><td>Draws fractals you can zoom into. <a href="https://diegomontanari.com/2026/08/01/viaggio-nellipnotico-mondo-dei-frattali-fract-ol-scuola-42/">Article</a></td><td>Algorithms</td></tr>
<tr><td><a href="minitalk"><b>minitalk</b></a></td><td>Two programs that talk using only two Unix signals. <a href="https://diegomontanari.com/2025/09/28/segnali-unix-il-cuore-della-comunicazione-tra-processi-minitalk-42/">Article</a></td><td>Systems</td></tr>
<tr><td rowspan="2" valign="top" width="20%"><b>Circle 3</b><br>Processes and threads</td><td><a href="philosophers"><b>philosophers</b></a></td><td>Five philosophers, five forks, no deadlock and no data race. <a href="https://diegomontanari.com/2026/03/21/il-problema-dei-filosofi-a-cena-una-sfida-di-programmazione-concorrente/">Article</a></td><td>Systems</td></tr>
<tr><td><a href="minishell"><b>minishell</b></a></td><td>A working shell: pipes, redirections, variables, signals. Built with pscarcin.</td><td>Systems</td></tr>
<tr><td rowspan="3" valign="top" width="20%"><b>Circle 4</b><br>Networks, graphics, C++</td><td><a href="netpractice"><b>NetPractice</b></a></td><td>Ten broken networks to fix by hand. <a href="https://diegomontanari.com/2026/09/06/sai-davvero-come-funziona-internet-net-practice-42/">Article</a></td><td>Systems</td></tr>
<tr><td><a href="https://github.com/diegomontanari-42/42-miniRT"><b>miniRT</b></a></td><td>A ray tracer: spheres, planes, cylinders, light and shadow. <b>In progress.</b></td><td>Algorithms</td></tr>
<tr><td><a href="cpp"><b>C++ 00 to 04</b></a></td><td>From classes to polymorphism.</td><td>Foundations</td></tr>
<tr><td rowspan="3" valign="top" width="20%"><b>Circle 5</b><br>Servers and containers</td><td><b>Inception</b></td><td>A small web infrastructure in Docker containers. <b>Next.</b></td><td>Systems</td></tr>
<tr><td><b>webserv</b></td><td>An HTTP server in C++. <b>Next.</b></td><td>Systems</td></tr>
<tr><td><b>C++ 05 to 09</b></td><td>Exceptions, templates and the STL. <b>Next.</b></td><td>Foundations</td></tr>
<tr><td rowspan="1" valign="top" width="20%"><b>Circle 6</b><br>The last one</td><td><b>ft_transcendence</b></td><td>The final project, a full web application. <b>Next.</b></td><td>Systems</td></tr>
</table>

The articles open in Italian: you can switch to English or French at the bottom right of the page.

## Exams

The exercises I practised on before each exam, solved in C.

<table>
<tr><th align="left">Exam</th><th align="left">What it covers</th><th align="left">Inside</th></tr>
<tr><td><a href="exams/exam02"><b>Exam&nbsp;02</b></a></td><td>C basics, from strings and bits to linked lists.</td><td>38&nbsp;exercises,&nbsp;4&nbsp;levels</td></tr>
<tr><td><a href="exams/exam03"><b>Exam&nbsp;03</b></a></td><td>Rewriting <code>scanf</code>, then backtracking: n queens, permutations, subsets.</td><td>7&nbsp;exercises,&nbsp;2&nbsp;levels</td></tr>
<tr><td><a href="exams/exam04"><b>Exam&nbsp;04</b></a></td><td>Processes, pipes and signals, then parsing.</td><td>5&nbsp;exercises,&nbsp;2&nbsp;levels</td></tr>
</table>

## By topic

<table>
<tr><td><b>Foundations: C and C++</b></td><td><a href="libft">libft</a> · <a href="ft_printf">ft_printf</a> · <a href="get_next_line">get_next_line</a> · <a href="cpp">C++ 00 to 04</a></td></tr>
<tr><td><b>Algorithms and graphics</b></td><td><a href="push_swap">push_swap</a> · <a href="fract-ol">fract-ol</a> · <a href="https://github.com/diegomontanari-42/42-miniRT">miniRT</a></td></tr>
<tr><td><b>Systems and networks</b></td><td><a href="born2beroot">Born2beRoot</a> · <a href="minitalk">minitalk</a> · <a href="philosophers">philosophers</a> · <a href="minishell">minishell</a> · <a href="netpractice">NetPractice</a></td></tr>
</table>

## Try one

Most projects build with `make`, on Linux:

```sh
git clone https://github.com/diegomontanari/42-Common-Core
cd 42-Common-Core/push_swap && make
./push_swap 5 2 4 1 3
```

The output is the list of moves that sorts the numbers.

---

More about me on [my profile](https://github.com/diegomontanari) and on [diegomontanari.com](https://diegomontanari.com/).
