[![Word Art](docs/images/wordArt.webp)](https://oi-wiki.org/)

# Chào mừng đến với **OI Wiki (Bản dịch tiếng Việt)**!

> **Lưu ý:** Đây là **bản dịch tiếng Việt phi chính thức** được thực hiện từ kho lưu trữ gốc [**OI-Wiki**](https://github.com/oi-wiki/oi-wiki).

* * *

## Giới thiệu dự án

Lập trình thi đấu (Competitive Programming — CP / OI / ICPC) ngày càng phát triển với độ khó và khối lượng kiến thức đồ sộ, trong khi tài liệu trên mạng thường phân tán, khiến người mới bắt đầu khó tiếp cận một cách có hệ thống.

**OI Wiki** hướng tới mục tiêu trở thành một trang tổng hợp kiến thức **Lập trình thi đấu** miễn phí, mở và được cập nhật liên tục, bao gồm kiến thức nền tảng, các dạng bài thường gặp, tư duy giải thuật, cấu trúc dữ liệu, toán học cũng như các công cụ hữu ích giúp người học tiếp cận và nâng cao trình độ nhanh chóng.

### Mục đích bản dịch

* Dự án bản dịch tiếng Việt này hoạt động hoàn toàn **phi lợi nhuận**, chỉ phục vụ mục đích học tập, tra cứu và ôn luyện Lập trình thi đấu (OI / ICPC) cho cộng đồng học sinh, sinh viên Việt Nam.
* Dự án tôn trọng tinh thần **tri thức tự do**, không thương mại hóa và giữ nguyên toàn bộ cấu trúc, ví dụ minh họa cũng như mã nguồn từ bản gốc.

### Công cụ dịch thuật & Đóng góp

* Toàn bộ nội dung tài liệu Markdown (`.md`) và chú thích mã nguồn trong kho lưu trữ này được dịch với sự hỗ trợ của mô hình AI **Gemini 4 Hydrogen (Medium)** thông qua tác tử **Antigravity**.
* Mặc dù quá trình dịch tuân thủ chặt chẽ bộ quy tắc thuật ngữ Lập trình thi đấu trong [`translate_rules.md`](translate_rules.md), bản dịch vẫn có thể tồn tại một số sai sót nhỏ về văn phong hoặc thuật ngữ chuyên ngành.
* Rất hoan nghênh cộng đồng đóng góp ý kiến, báo lỗi (mở Issue) hoặc gửi **Pull Request** để cùng hoàn thiện bản dịch ngày càng chuẩn xác và tự nhiên hơn.

* * *

## Triển khai cục bộ (Local Deployment)

Dự án sử dụng [MkDocs](https://github.com/mkdocs/mkdocs) để xây dựng trang web tĩnh (tương tự trang gốc tại [oi-wiki.org](https://oi-wiki.org)).

Bạn có thể chạy thử hoặc build tài liệu ngay trên máy cá nhân (**yêu cầu cài đặt Python 3 và `uv`**):

```bash
git clone <url-cua-kho-luu-tru-nay> --depth=1

cd Vietnamese_OI-Wiki

# Cài đặt uv (nếu chưa cài đặt)
pip install uv

# Cài đặt các gói phụ thuộc
uv sync

# Cài đặt giao diện tùy chỉnh (trên Windows, hãy chạy bằng Git Bash)
# Quá trình cài đặt sẽ tải tài nguyên từ mạng, có thể cấu hình liên kết tải tại:
# .gitmodules (url) và scripts/pre-build/install-theme-vendor.sh (MATHJAX_URL, MATHJAX_FONT_URL)
./scripts/pre-build/install-theme.sh

# Chọn một trong hai cách sau:
# 1. Chạy máy chủ cục bộ, truy cập http://127.0.0.1:8000 để xem trước
uv run mkdocs serve -v

# 2. Build ra các trang HTML tĩnh trong thư mục site/
uv run mkdocs build -v

# Xem hướng dẫn các lệnh và tham số của mkdocs
uv run mkdocs --help
```

Nếu MkDocs báo thiếu MathJax khi chạy với theme đã cài, chạy `./scripts/pre-build/install-theme-vendor.sh` rồi khởi động lại `mkdocs serve`.

Để render MathJax phía máy chủ giống bản triển khai chính thức, bạn có thể tham khảo quy trình trong [`.github/workflows/build.yml`](.github/workflows/build.yml) (yêu cầu cài đặt Node.js và Yarn).

* * *

## Bản quyền & Giấy phép

<a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/"><img alt="Giấy phép Creative Commons" style="border-width:0" src="https://i.creativecommons.org/l/by-sa/4.0/88x31.png" /></a><br />Trừ khi có ghi chú khác, toàn bộ nội dung tài liệu (không bao gồm phần mã nguồn) được phát hành theo giấy phép <a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/">Creative Commons Attribution-ShareAlike 4.0 International (CC BY-SA 4.0)</a>, kèm theo <a href="https://github.com/zTrix/sata-license">The Star And Thank Author License</a>. Phần mã nguồn trong kho lưu trữ được phát hành theo giấy phép **MIT** (trừ các tệp có quy định riêng).

Mọi quyền tác giả và ghi công thuộc về đội ngũ **OI Wiki Team** cùng các cộng tác viên của kho lưu trữ gốc tại [https://github.com/oi-wiki/oi-wiki](https://github.com/oi-wiki/oi-wiki).

Nếu bạn muốn trích dẫn dự án **OI Wiki** gốc, có thể sử dụng BibTeX sau:

```bibtex
@misc{oiwiki,
  author = {OI Wiki Team},
  title = {OI Wiki},
  year = {2016},
  publisher = {GitHub},
  journal = {GitHub Repository},
  howpublished = {\url{https://github.com/OI-wiki/OI-wiki}},
}
```

* * *

## Ghi công

Xin gửi lời cảm ơn chân thành đến đội ngũ **OI Wiki Team** và toàn thể các [cộng tác viên](https://github.com/OI-wiki/OI-wiki/graphs/contributors) của dự án gốc đã xây dựng nên nguồn tài nguyên quý giá này cho cộng đồng Lập trình thi đấu.
