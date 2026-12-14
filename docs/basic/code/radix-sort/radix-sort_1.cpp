#include <iostream>
#include <vector>
using namespace std;
// --8<-- [start:core]
constexpr unsigned MAXN = 1000;  // Số lượng phần tử cần sắp xếp
constexpr unsigned RADIX = 10;   // Cơ số
constexpr unsigned powRADIX[10] = {1,         10,        100,     1000,
                                   10000,     100000,    1000000, 10000000,
                                   100000000, 1000000000};  // Lũy thừa của RADIX

unsigned get_digit(unsigned value, int digit)  // Trích xuất chữ số thứ digit
{
  return (value / powRADIX[digit]) % RADIX;
}

void MSD_radix_sort(unsigned* begin, unsigned* end, int digit)
// Biểu thị các phần tử trong [begin,end) (hệ thập phân) hiện có các chữ số đầu giống nhau
// Chỉ còn digit chữ số cuối (từ vị trí digit-1 đến 0) cần sắp xếp
// Ví dụ gọi hàm: MSD_radix_sort(a,a+n,10)
{
  if (begin >= end)  // Đoạn rỗng
  {
    return;
  }
  /**Sắp xếp đếm (cách viết cá nhân, chỉ để tham khảo)**/
  static unsigned cnt[RADIX + 1],
      tmp[MAXN + 5];  // Do các tầng đệ quy khác nhau không dùng đồng thời mảng cnt, tmp
                      // (mỗi tầng dùng xong mới gọi tầng tiếp theo), dùng từ khóa static
                      // giúp tiết kiệm bộ nhớ
  vector<unsigned> beg;
  beg.resize(RADIX + 1);  // Truy cập vào beg có thể xung đột, dùng biến cục bộ
  for (int i = 0; i <= RADIX; i++) {
    cnt[i] = beg[i] = 0;  // Xóa sạch mảng là một thói quen tốt
  }
  for (unsigned* it = begin; it != end; it++)  // Đếm
  {
    int bitVal = get_digit(*it, digit - 1);
    cnt[bitVal] += 1;
  }
  beg[0] = 0;  // Tính vị trí bắt đầu lưu của mỗi chữ số (độ dời)
  for (int i = 1; i <= RADIX; i++) {
    beg[i] = beg[i - 1] + cnt[i - 1];
  }
  // Tính thêm beg[RADIX] để có thể định nghĩa trực tiếp phạm vi của i là [beg[i],beg[i+1])
  // mà không lo beg[i+1] bị vượt quá giới hạn
  for (int i = 0; i < RADIX; i++) {
    cnt[i] = 0;
  }
  for (unsigned* it = begin; it != end; it++)  // Đưa kết quả sắp xếp đếm vào tmp
  {
    unsigned bitVal = get_digit(*it, digit - 1);  // Trích xuất chữ số thứ digit - 1
    // Duyệt theo thứ tự ban đầu, đây là phần tử thứ cnt[bitVal]+1 có chữ số thứ digit-1 bằng bitVal
    tmp[beg[bitVal] + cnt[bitVal]] = *it;
    cnt[bitVal]++;
  }
  for (unsigned* it = begin; it != end; it++)  // Sao chép tmp trở lại mảng gốc
  {
    *it = tmp[it - begin];
  }
  /**Đệ quy sắp xếp chữ số tiếp theo của từng thùng**/
  if (digit == 1)  // Đã là chữ số thấp nhất
  {
    return;
  }
  for (int i = 0; i < RADIX; i++)  // Đệ quy sắp xếp chữ số tiếp theo
  {
    MSD_radix_sort(begin + beg[i], begin + beg[i + 1], digit - 1);
  }
}

// --8<-- [end:core]
unsigned a[MAXN + 5];

int main() {
  int n;
  cin >> n;
  for (int i = 1; i <= n; i++) cin >> a[i];
  MSD_radix_sort(a + 1, a + n + 1, 10);
  for (int i = 1; i <= n; i++) cout << a[i] << " \n"[i == n];
}
