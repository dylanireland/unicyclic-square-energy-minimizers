# Exact check (rational arithmetic only) of the two numerical facts in Lemma 4.1 of paper.tex,
# which the paper proves by hand:
#   (i)  |D(H(6,5))| > 2(sec(pi/9) - 1)   where H(6,5) is C_5 with a pendant vertex,
#        characteristic polynomial x^6 - 6x^4 + 8x^2 - 2x - 1;
#   (ii) D(paw) > 2(sec(pi/7) - 1)        paw = triangle with a pendant vertex,
#        characteristic polynomial x^4 - 4x^2 - 2x + 1.
# Roots are isolated by sign changes at rational points and refined by bisection.
from fractions import Fraction as Fr
def ev(p, x):
    r = Fr(0)
    for c in p: r = r * x + c
    return r
def isolate(p, lo, hi, steps):
    deg = len(p) - 1
    xs = [lo + (hi - lo) * Fr(i, steps) for i in range(steps + 1)]
    iv = []
    for a, b in zip(xs, xs[1:]):
        fa, fb = ev(p, a), ev(p, b)
        assert fa != 0 and fb != 0
        if (fa > 0) != (fb > 0): iv.append((a, b))
    assert len(iv) == deg, (len(iv), deg)   # deg sign changes: all roots real, simple, isolated
    out = []
    for a, b in iv:
        for _ in range(40):
            m = (a + b) / 2
            fm = ev(p, m)
            if fm == 0: a = b = m; break
            if (fm > 0) == (ev(p, a) > 0): a = m
            else: b = m
        out.append((a, b))
    return out
def Dbounds(iv):
    lo = hi = Fr(0)
    for a, b in iv:
        assert not (a < 0 < b)
        if a >= 0: lo += a * a; hi += b * b
        else: lo -= a * a; hi -= b * b
    return lo, hi
# upper bounds for sec(pi/k) - 1 from cos x >= 1 - x^2/2 and pi < 22/7
def secbound(k):
    x = Fr(22, 7) / k
    c = 1 - x * x / 2
    return 1 / c - 1
p65 = [1, 0, -6, 0, 8, -2, -1]
lo, hi = Dbounds(isolate(p65, Fr(-29, 7), Fr(29, 7), 811))
print("D(H(6,5)) in [%.9f, %.9f]" % (float(lo), float(hi)))
b9 = 2 * secbound(9)
print("2(sec(pi/9)-1) <= %.9f" % float(b9))
assert hi < 0 and -hi > b9
paw = [1, 0, -4, -2, 1]
lo, hi = Dbounds(isolate(paw, Fr(-29, 7), Fr(29, 7), 811))
print("D(paw) in [%.9f, %.9f]" % (float(lo), float(hi)))
b7 = 2 * secbound(7)
print("2(sec(pi/7)-1) <= %.9f" % float(b7))
assert lo > b7
print("both certificates hold")
