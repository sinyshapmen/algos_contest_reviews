import sys
input = sys.stdin.readline
from math import log, exp

n = int(input())
mas = list(map(float, input().split()))
q = int(input())

prefs = [0] * n
prefs[0] = log(mas[0])

for r in range(1, len(mas)):
    prefs[r] = prefs[r - 1] + log(mas[r])

for _ in range(q):
    le, r = map(int, input().split())

    if le == 0:
        kor = prefs[r]
    else:
        kor = prefs[r] - prefs[le - 1]
        
    print(f'{exp(kor/(r - le + 1)):.10f}')

