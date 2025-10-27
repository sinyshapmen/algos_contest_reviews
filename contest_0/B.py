from math import exp, log  
import sys 
from typing import List


def find_root(num: int, vector: List[float], left: int, right: int) -> str:
    prefs: List[float] = [0.0] * num
    prefs[0] = log(vector[0])

    for r in range(1, len(vector)):
        prefs[r] = prefs[r - 1] + log(vector[r])

    if left == 0:
        root = prefs[right]
    else:
        root = prefs[right] - prefs[left - 1]

    result = f'{exp(root/(right - left + 1)):.10f}'

    return result


readline = sys.stdin.readline
num = int(input())
vector = list(map(float, input().split()))
tasks = int(input())

for _ in range(tasks):
    left, right = map(int, input().split())
    print(find_root(num, vector, left, right))
