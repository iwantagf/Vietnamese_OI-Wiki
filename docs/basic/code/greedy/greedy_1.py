from heapq import heappush, heapreplace

a = [tuple(map(int, input().split())) for _ in range(int(input()))]
a.sort(key=lambda job: job[0])  # Sắp xếp tăng dần theo thời hạn

ans = 0  # Lưu tổng lợi nhuận
q = []  # Min-heap duy trì giá trị nhỏ nhất
for d, p in a:
    if d <= len(q):  # Quá thời hạn
        if q[0] < p:  # Hối hận
            ans += p - heapreplace(q, p)
    else:  # Thêm trực tiếp vào hàng đợi
        ans += p
        heappush(q, p)
print(ans)
