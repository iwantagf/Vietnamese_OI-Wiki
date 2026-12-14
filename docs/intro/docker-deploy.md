Trang này sẽ giới thiệu cách triển khai môi trường **OI Wiki** bằng Docker.

???+ warning "Cảnh báo"
    Các bước sau đây phải được thực hiện dưới tài khoản người dùng root hoặc người dùng thuộc nhóm docker.

## Kéo (pull) image **OI Wiki**

```bash
# Chạy một trong các lệnh sau trên máy chủ (host)
# Image Docker Hub (kho lưu trữ image chính thức)
docker pull 24oi/oi-wiki
# Image DaoCloud Hub (kho lưu trữ image nội địa Trung Quốc)
docker pull daocloud.io/sirius/oi-wiki
# Image Tencent Hub (kho lưu trữ image nội địa Trung Quốc)
docker pull ccr.ccs.tencentyun.com/oi-wiki/oi-wiki
```

## Tự build image

```bash
# Chạy các lệnh sau trên máy chủ (host)
# Clone kho lưu trữ Git
git clone https://github.com/OI-wiki/OI-wiki.git
cd OI-wiki/
# Build image
docker build -t [name][:tag] . --build-arg [variable1]=[value1] [variable2]=[value2]...
```

-   (Bắt buộc) Đặt `[name]` để thiết lập tên image, (tùy chọn) đặt `[tag]` để thiết lập thẻ (tag) cho image (nếu đặt, tên image khi chạy sẽ gồm hai phần).
-   Có thể thiết lập biến môi trường thông qua tham số `--build-arg`.

Các biến môi trường có thể sử dụng:

-   Có thể đặt `WIKI_REPO` để sử dụng trang mirror của kho lưu trữ Wiki (nếu không đặt sẽ tự động sử dụng GitHub)
-   Có thể đặt `PYPI_MIRROR` để sử dụng trang mirror của kho lưu trữ PyPI (nếu không đặt sẽ tự động sử dụng PyPI chính thức)
    -   Tại Trung Quốc đại lục khuyên dùng trang mirror TUNA `https://pypi.tuna.tsinghua.edu.cn/simple/`
-   Có thể đặt `LISTEN_IP` để thay đổi IP lắng nghe (nếu không đặt mặc định là `0.0.0.0`, tức là lắng nghe truy cập từ mọi IP)
-   Có thể đặt `LISTEN_PORT` để thay đổi cổng lắng nghe (nếu không đặt mặc định là `8000`)

Ví dụ:

```bash
docker build -t OI_Wiki . --build-arg WIKI_REPO=https://hub.fastgit.xyz/OI-wiki/OI-wiki.git PYPI_MIRROR=https://pypi.tuna.tsinghua.edu.cn/simple/
# Build một image có tên là OI_Wiki (tag mặc định), sử dụng dịch vụ FastGit để tăng tốc độ clone và sử dụng trang mirror TUNA.
```

## Chạy container

```bash
# Chạy lệnh sau trên máy chủ (host)
docker run -d -it [image]
```

-   (Bắt buộc) Đặt `[image]` để thiết lập image. Ví dụ, nếu kéo từ Docker Hub thì là `24oi/oi-wiki`; nếu kéo từ DaoCloud Hub thì là `daocloud.io/sirius/oi-wiki`.
-   (Bắt buộc) Đặt `-p [port]:8000` để ánh xạ cổng của container ra cổng của máy chủ (nếu không ghi câu lệnh này thì mặc định không mở cổng. Khi thiết lập vui lòng thay `[port]` bằng cổng trên máy chủ). Sau khi thiết lập, bạn có thể truy cập **OI Wiki** trên máy chủ bằng `http://127.0.0.1:[port]`.
-   Đặt `--name [name]` để thiết lập tên container. (Mặc định trống. Khi thiết lập vui lòng thay `[name]` bằng tên container tùy chỉnh. Nếu muốn xem id của container, hãy nhập `docker ps`)

## Sử dụng container

???+ note "Ghi chú"
    Ví dụ được triển khai dựa trên Ubuntu latest.

Truy cập vào container:

```bash
# Chạy lệnh sau trên máy chủ (host)
docker exec -it [name] /bin/bash
```

Nếu bỏ `-d` trong lệnh chạy container ở trên, bạn có thể truy cập trực tiếp vào bash của container, sau khi thoát container sẽ dừng lại; nếu thêm `-d` thì container sẽ chạy ngầm, vui lòng dừng thủ công. Lệnh truy cập container ở trên áp dụng cho cách chạy có thêm `-d`.

Cách dùng đặc biệt:

```bash
# Chạy các lệnh sau bên trong container
# Cập nhật kho lưu trữ git
wiki-upd

# Sử dụng giao diện (theme) tùy chỉnh của chúng tôi
wiki-theme

# Build mkdocs, sẽ nhận được các trang tĩnh trong thư mục site
wiki-bld

# Build mkdocs và render MathJax, sẽ nhận được các trang tĩnh trong thư mục site
wiki-bld-math

# Chạy một máy chủ (server), truy cập http://127.0.0.1:8000 trong container hoặc http://127.0.0.1:[port] trên máy chủ để xem kết quả
wiki-svr

# Sửa định dạng Markdown
wiki-o
```

Thoát container:

```bash
# Chạy lệnh sau bên trong container
# Thoát
exit
```

## Dừng container

```bash
# Chạy lệnh sau trên máy chủ (host)
docker stop [name]
```

## Khởi động container

```bash
# Chạy lệnh sau trên máy chủ (host)
docker start [name]
```

## Khởi động lại container

```bash
# Chạy lệnh sau trên máy chủ (host)
docker restart [name]
```

## Xóa container

```bash
# Chạy lệnh sau trên máy chủ (host)
# Vui lòng dừng container trước khi xóa
docker rm [name]
```

## Cập nhật image

Chỉ cần `pull` lại một lần là được, thông thường sẽ không cập nhật.

## Xóa image

```bash
# Chạy lệnh sau trên máy chủ (host)
# Vui lòng xóa các container được tạo từ image oi-wiki trước khi xóa
docker rmi [image]
```

## Thắc mắc

Nếu bạn có thắc mắc, hoan nghênh mở [issue](https://github.com/OI-wiki/OI-wiki/issues/new/choose)!
