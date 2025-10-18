string = input().strip()
under = input().strip()

sequence = list(map(int, input().split()))


def check(mid, under, string):
    dels = [False] * len(string)
    for i in range(mid):
        dels[sequence[i] - 1] = True

    cur = 0
    for i in range(len(string)):
        if dels[i]:
            continue
        if cur < len(under) and string[i] == under[cur]:
            cur += 1
    return cur == len(under)


def algorythm(string, under, sequence):
    left = 0
    right = len(sequence)

    while left < right:
        mid = (left + right + 1) // 2 
        if check(mid, under, string):
            left = mid
        else:
            right = mid - 1

    return left


print(algorythm(string, under, sequence))
