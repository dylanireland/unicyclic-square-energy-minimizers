# The unicyclic graphs with the smallest positive and negative square energy

By Dylan Ireland, January 2027. Not peer reviewed. Corrections are welcome: please open an issue.

Six mathematicians compared all networks of a certain kind with up to 18 points. The same two shapes always won, apart from a
few very small cases, and they asked whether this goes on for ever [1]. The note in this repository, [paper.tex](paper.tex),
proves that it does.

The paper is on Hexagon: [hexagon:2701.00400](https://hexagonmath.org/2701.00400).

## Networks and their numbers

A network (a graph) has points, and some pairs of points are joined by lines. Write a number on every point. Now replace the
number on each point by the sum of the numbers on its neighbors. For a few special choices of the numbers this multiplies
all of them by the same factor. These factors are called the eigenvalues of the network. A network with n points has n of
them, if they are counted in the right way.

Example: three points, each joined to the two others. If all points carry the number 1, every point gets 1 + 1 = 2, so 2 is an
eigenvalue. If the points carry 1, -1 and 0, they get -1, 1 and 0, so -1 is an eigenvalue, and it counts twice. The list is 2, -1, -1.

The positive square energy is the sum of the squares of the positive eigenvalues, here 4. The negative square energy is the
same for the negative ones, here 1 + 1 = 2. Together they always give twice the number of lines. The interesting question is
how the total is divided.

## The question and the answer

Look at connected networks with exactly one closed loop. They have as many lines as points, so the two energies add up to 2n. If
the loop has an even number of points, both are equal to n. If it has an odd number of points, they are different. How
small can each of them be?

The winners look like this. Take a loop, join one new point to one point of the loop, and let all remaining points hang
on the new point.

| Number of points | Smallest negative square energy (loop of 3) | Smallest positive square energy (loop of 5) |
| --- | --- | --- |
| 6 | 5.073208 | 5.854800 |
| 7 | 6.060343 | 6.797054 |
| 8 | 7.051905 | 7.786641 |
| 12 | 11.034519 | 11.774708 |

The note proves:

- With 4 or more points the shape with a loop of 3 has the smallest negative square energy, and no other network with one loop
  reaches it.
- With 6 or more points the shape with a loop of 5 has the smallest positive square energy, and no other network with one loop
  reaches it.
- For every odd length of the loop, the shape of this kind is the one for which the two energies differ most among all networks
  with one loop of this length and the same number of points, if there are points outside the loop.
- The second places are known too: from 6 points on for the negative and from 8 points on for the positive square energy, the only
  runner-up is the winner with one of its hanging points moved to the end of another one.
- There is also a rule that says which of the two energies is larger for some networks with several odd loops.

## The idea

Ning and Zeng [2] wrote the difference of the two energies as the area under a curve. The curve depends on the number of ways
to choose lines without common points. Whatever hangs on the loop makes the curve lower. So one looks for the attached tree that
lowers it least. It turns out that one tree is best at every place of the curve at the same time, and then the areas
compare in the same way.

## Check it

    sh run_checks.sh

This needs Python 3 and a C++ compiler, and it takes a few minutes at most. It runs four programs.

- `certificate.py` calculates with fractions and checks the two numerical facts in the proof. The last line has to be "both
  certificates hold". The paper also proves these facts by hand.
- `test_formula.cpp` compares the area formula with the eigenvalues on 1500 networks.
- `test_extremal.cpp` compares 10704 random networks with the winners.
- `test_sign.cpp` tests the rule for several odd loops on about 160000 random networks.

Each of the last three has to report "failures: 0". They only cover examples and use rounded numbers. That the statements
hold in general rests on the proofs, which do not use the programs.

## Earlier work

- A. Abiad, L. de Lima, D. N. Desai, K. Guo, L. Hogben and J. Madrid [1] made the computation for 3 to 18 points, found the two
  shapes and asked the question (Question 4.40).
- S. Akbari, H. Kumar, B. Mohar, S. Pragada and S. Zhang [3] calculated the energies of a loop alone and conjectured which energy is
  larger for networks with one loop. B. Ning and J. Zeng [2] proved this. Our proof starts from their formula.
- S. Akbari, F.-T. Hu and Y.-Y. Liu [4] compared a network with one loop with the loop alone. We use this comparison too.
- F.-T. Hu [5] treats the smallest positive square energy for networks with more lines than points, with a related method.

How the work was made is stated in the Acknowledgments of the note.

1. A. Abiad, L. de Lima, D. N. Desai, K. Guo, L. Hogben and J. Madrid, [Positive and negative square energies of
   graphs](https://arxiv.org/abs/2303.11930), *Electronic Journal of Linear Algebra* 39 (2023), 307-326.
2. B. Ning and J. Zeng, [A proof of a conjecture on positive and negative square energies of unicyclic
   graphs](https://arxiv.org/abs/2605.24668), 2026.
3. S. Akbari, H. Kumar, B. Mohar, S. Pragada and S. Zhang, [Refinement of a conjecture on positive square energy of
   graphs](https://arxiv.org/abs/2506.07264), 2025.
4. S. Akbari, F.-T. Hu and Y.-Y. Liu, [Positive square energy of graphs with minimum degree at least
   two](https://arxiv.org/abs/2609.06778), 2026.
5. F.-T. Hu, [The minimum positive square energy of connected graphs with at least two independent
   cycles](https://doi.org/10.5281/zenodo.25405317), 2026.

The note has the full list of references.

## License and citation

Programs: MIT License. Note and text: CC BY 4.0. See [LICENSE](LICENSE) and [LICENSE-TEXT.md](LICENSE-TEXT.md). To cite
this work, use [CITATION.cff](CITATION.cff) or the "Cite this repository" button on GitHub.
