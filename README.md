# Three projections at finite scales

Take a finite set of pairs of rational numbers on which each of x, y and x + y takes at most N values. How many values can bx + ay take there, for coprime integers a and b? Write F(N) for the largest number, and H = max(|a|, |b|, |a − b|).

> **Theorem.** For N ≤ H the answer is exactly ⌈3N²/4⌉. For a fixed m, and N much larger than H^(m−1) but much smaller than H^m, it is asymptotically **λ_m · N²**. Here λ_m is the probability that the sum of two random points of the unit ball in dimension m lies in the ball again.

So on a logarithmic scale the largest fraction of N² goes down in steps: 0.75, 0.5865, 0.46875 and so on. The paper derives the exact limit of the scaled sum–difference exponent for sets of size up to H^L, the first drop just above H, and explicit finite sets close to Shin's Gaussian example.

- The paper: [PDF](paper/main.pdf), [source](paper/main.tex), [Hexagon 2612.10282](https://hexagonmath.org/2612.10282), [interactive page](https://onlytheorems.com/paper/finite-scale-projections)
- Programs: [table.cpp](check/table.cpp) for the table of small values, [constants.py](check/constants.py) for λ_m and the limits

The question comes from Terence Tao ([arXiv:2511.15135](https://arxiv.org/abs/2511.15135)), and the Gaussian example from Tristan Shin ([arXiv:2612.36044](https://arxiv.org/abs/2612.36044)). The upper bounds use theorems of Xuancheng Shao and of Shao and Max Wenqiang Xu. The companion paper [The leading constant for three rational projections](https://github.com/macklpgr/three-rational-projections) treats sets of any size.

## Run the programs

The proofs don't use them.

```sh
python3 check/constants.py                       # expected output in check/constants.txt
c++ -O2 -std=c++17 -o table check/table.cpp
./table 5 1 3                                    # N = 5, smallest |coefficient| p = 1, H = 3
```

[check/table.txt](check/table.txt) has the values that take less than half a minute each. For N = 6 and H = 5 the search takes a few minutes. The table program works modulo the prime 2^31 − 1.

## Who did what

The mathematics was found and written by AI systems run by Mack Grenfell. GPT-6.3 Astra, working in Codex, found the theorems and wrote the first proofs. Claude Opus 5.6 checked these proofs again step by step, chose the results, rewrote the text and wrote the programs.

No person has checked the proofs, there is no formal verification, and the paper has not been peer reviewed. If you find a mistake, please open an issue.

Code is under the MIT licence, and the paper is under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
