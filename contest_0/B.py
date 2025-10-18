from math import exp, log  
import sys 

readline = sys.stdin.readline

num = int(input())
vector = list(map(float, input().split()))
tasks = int(input())


def algorythm(num, vector, left, right):
    prefs = [0] * num
    prefs[0] = log(vector[0])

    for r in range(1, len(vector)):
        prefs[r] = prefs[r - 1] + log(vector[r])

    if left == 0:
        kor = prefs[right]
    else:
        kor = prefs[right] - prefs[left - 1]

    result = f'{exp(kor/(right - left + 1)):.10f}'

    return result


for _ in range(tasks):
    left, right = map(int, input().split())
    print(algorythm(num, vector, left, right))
