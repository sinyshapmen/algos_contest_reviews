from typing import List

def check_subsequence(mid: int, under: str, string: str, sequence: List[int]) -> bool:
    dels: List[bool] = [False] * len(string)
    for i in range(mid):
        dels[sequence[i] - 1] = True

    cur = 0
    for i in range(len(string)):
        if dels[i]:
            continue
        if cur < len(under) and string[i] == under[cur]:
            cur += 1

    return cur == len(under)


def binary_search(string: str, under: str, sequence: List[int]) -> int:
    left: int = 0
    right: int = len(sequence)

    while left < right:
        mid: int = (left + right + 1) // 2
        if check_subsequence(mid, under, string, sequence):
            left = mid
        else:
            right = mid - 1

    return left


string = input().strip()
under = input().strip()
sequence = list(map(int, input().split()))

print(binary_search(string, under, sequence))
