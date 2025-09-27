s = input().strip()
t = input().strip()
p = list(map(int, input().split()))


def check(mid):
    dels = [False] * len(s)
    for i in range(mid):
        dels[p[i] - 1] = True

    cur = 0
    for i in range(len(s)):
        if dels[i]:
            continue
        if cur < len(t) and s[i] == t[cur]:
            cur += 1
    return cur == len(t)


left, right = 0, len(p)
while left < right:
    mid = (left + right + 1) // 2 
    if check(mid):
        left = mid
    else:
        right = mid - 1

print(left)
