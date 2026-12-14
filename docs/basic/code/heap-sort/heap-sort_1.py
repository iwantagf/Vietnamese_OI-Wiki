# --8<-- [start:sort]
def sift_down(arr, start, end):
    # Tính chỉ số của nút cha và nút con
    parent = int(start)
    child = int(parent * 2 + 1)
    while child <= end:  # Chỉ so sánh khi chỉ số nút con nằm trong phạm vi
        # So sánh kích thước hai nút con trước, chọn nút lớn nhất
        if child + 1 <= end and arr[child] < arr[child + 1]:
            child += 1
        # Nếu nút cha lớn hơn nút con, nghĩa là đã điều chỉnh xong, thoát khỏi hàm ngay
        if arr[parent] >= arr[child]:
            return
        else:  # Ngược lại, hoán đổi nội dung cha con, rồi nút con tiếp tục so sánh với nút cháu
            arr[parent], arr[child] = arr[child], arr[parent]
            parent = child
            child = int(parent * 2 + 1)


def heap_sort(arr, len):
    # Bắt đầu sift down từ nút cha của nút cuối cùng để hoàn thành việc tạo heap (heapify)
    i = (len - 2) // 2
    while i >= 0:
        sift_down(arr, i, len - 1)
        i -= 1
    # Hoán đổi phần tử đầu tiên với phần tử ngay trước các phần tử đã sắp xếp, sau đó điều chỉnh lại (các phần tử trước phần tử vừa điều chỉnh) cho đến khi sắp xếp xong
    i = len - 1
    while i > 0:
        arr[0], arr[i] = arr[i], arr[0]
        sift_down(arr, 0, i - 1)
        i -= 1


# --8<-- [end:sort]

if __name__ == "__main__":
    import sys

    data = list(map(int, sys.stdin.buffer.read().split()))
    a = data[1 : data[0] + 1]
    heap_sort(a, len(a))
    print(*a)
