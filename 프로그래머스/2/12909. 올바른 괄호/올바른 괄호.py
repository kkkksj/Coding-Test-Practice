from collections import deque

def solution(s):
    answer = True
    q = deque()
    
    for c in s:
        if (not q) or c=='(':
            q.append(c)
        elif c==')' and q[-1] == '(':
            q.popleft()
    if q:
        answer = False
        
    return answer