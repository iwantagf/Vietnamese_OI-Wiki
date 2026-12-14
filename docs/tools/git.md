???+ note "Note"
    Trang này sẽ tập trung giới thiệu về hệ thống quản lý phiên bản Git. Đối với các nội dung liên quan đến GitHub, vui lòng tham khảo [Trợ giúp GitHub](https://docs.github.com/cn) và [Cách tham gia - OI Wiki](../intro/htc.md).

Git là một trong những hệ thống quản lý phiên bản được sử dụng rộng rãi nhất hiện nay. **OI Wiki** cũng sử dụng Git làm hệ thống quản lý phiên bản.

## Cài đặt

Xem tại [Git - Downloads](https://git-scm.com/downloads).

## Cấu hình

Dựa trên phạm vi áp dụng của tệp cấu hình, Git chia các tệp cấu hình thành các cấp độ khác nhau, trong đó có hai cấp độ thường dùng hơn cả[^note1]:

1.  Tệp cấu hình toàn cục (global) áp dụng cho người dùng hiện tại; mỗi khi người dùng này thao tác trên bất kỳ kho lưu trữ nào trên hệ thống, tệp cấu hình này đều sẽ được tra cứu.
2.  Tệp cấu hình áp dụng cho kho lưu trữ hiện tại.

Khi nhiều tệp cấu hình cùng thiết lập một tùy chọn, thiết lập cục bộ sẽ tự động ghi đè thiết lập toàn cục. Do đó, nếu cần áp dụng một thiết lập riêng cho một kho lưu trữ nào đó, bạn chỉ cần thay đổi thiết lập riêng trong kho lưu trữ đó mà không làm ảnh hưởng đến thiết lập toàn cục.

Việc chỉnh sửa tệp cấu hình cần sử dụng lệnh `git config`.

### Thiết lập thông tin người dùng

Sau khi cài đặt Git, việc đầu tiên cần làm là thiết lập tên người dùng và email của bạn. Những thông tin này sẽ được sử dụng trong mỗi lần commit.

```console
$ git config --global user.name "OI Wiki"
$ git config --global user.email oi-wiki@example.com
```

???+ note "Note"
    Tên người dùng và email được đưa ra ở đây chỉ mang tính chất minh họa. Khi cấu hình theo nội dung trang này, hãy nhớ thay đổi tên người dùng và email thành thông tin của chính bạn.

Tùy chọn `--global` ở đây biểu thị việc chỉnh sửa cấu hình toàn cục, tức là thiết lập này có hiệu lực đối với tất cả các kho lưu trữ của người dùng hiện tại. Nếu không thêm tùy chọn `--global`, mặc định sẽ chỉnh sửa tệp cấu hình của kho lưu trữ hiện tại.

Nếu muốn thay đổi thiết lập riêng cho một kho lưu trữ nào đó, bạn chỉ cần chạy lệnh không có `--global` trong thư mục của kho lưu trữ đó.

### Cấu hình trình soạn thảo

```console
$ git config --global core.editor emacs
```

Chạy lệnh trên sẽ đổi trình soạn thảo thành [Emacs](./editor/emacs.md).

Trên Windows, trình soạn thảo mặc định của Git có thể được chọn khi cài đặt Git (xem phần trước). Nếu muốn thay đổi sau đó, hãy nhập lệnh trên vào Git Bash, thay tên trình soạn thảo bằng đường dẫn tuyệt đối của trình soạn thảo rồi chạy lệnh.

### Hiển thị cấu hình

Có thể dùng lệnh `git config -l` để liệt kê tất cả các tham số cấu hình đã thiết lập hiện tại. Sử dụng `git config --global -l` để liệt kê tất cả cấu hình toàn cục.

## Thao tác kho lưu trữ cơ bản

### Tạo mới kho lưu trữ Git

Việc tạo mới một kho lưu trữ Git rất đơn giản, bạn chỉ cần nhập lệnh sau trong thư mục muốn tạo kho lưu trữ:

```console
$ git init
```

Git sẽ tạo một thư mục `.git` mới trong thư mục hiện tại, và một kho lưu trữ đã được tạo xong như vậy.

Nếu muốn sao chép (clone) một kho lưu trữ về máy tính của mình (ví dụ như sao chép mã nguồn của **OI Wiki** về máy để chỉnh sửa), bạn chỉ cần dùng lệnh `git clone`:

```console
$ git clone https://github.com/OI-wiki/OI-wiki
```

???+ note "Liên kết đến kho lưu trữ từ xa"
    Liên kết kho lưu trữ được đưa ra ở đây là liên kết HTTP(S), tức là chúng ta sử dụng phương thức HTTP(S) để kết nối tới kho lưu trữ từ xa.
    
    Trên thực tế, có nhiều cách để kết nối tới kho lưu trữ từ xa. Trong đó, ssh thuận tiện và an toàn hơn; chúng tôi sẽ giới thiệu ngắn gọn cách sử dụng nó trong phần "Quản lý kho lưu trữ từ xa".

Như vậy, nội dung của kho lưu trữ được clone sẽ được lưu vào một thư mục mới cùng tên với kho lưu trữ trong thư mục hiện tại. Trong ví dụ này, một thư mục mới tên là `OI-wiki` sẽ xuất hiện trong thư mục hiện tại.

### Theo dõi tệp

Sau khi thay đổi các tệp trong kho lưu trữ, bạn cần đưa những thay đổi này vào quản lý phiên bản.

Sử dụng lệnh `git status` để xem trạng thái hiện tại của các tệp trong kho lưu trữ.

Ví dụ, sau khi thêm mới một tệp `README.md` vào một kho lưu trữ trống, kết quả khi chạy lệnh `git status` sẽ như sau:

<!-- scripts.linter.preprocess.fix_details off -->

```console
$ git status
On branch master

No commits yet

Untracked files:
  (use "git add <file>..." to include in what will be committed)

        README.md

nothing added to commit but untracked files present (use "git add" to track)
```

<!-- scripts.linter.preprocess.fix_details on -->

"Untracked files" ở đây chỉ những tệp trước đó chưa được Git đưa vào theo dõi phiên bản. Nếu tệp chưa được theo dõi phiên bản, các thay đổi đối với tệp đó sẽ không được Git ghi lại.

Chạy lệnh `git add <tệp>` có thể đưa tệp được chỉ định vào theo dõi phiên bản.

<!-- scripts.linter.preprocess.fix_details off -->

```console
$ git add README.md # Đưa tệp này vào theo dõi phiên bản
$ git status
On branch master

No commits yet

Changes to be committed:
  (use "git rm --cached <file>..." to unstage)

        new file:   README.md
```

<!-- scripts.linter.preprocess.fix_details on -->

Lúc này `README.md` đã được đưa vào theo dõi phiên bản và đặt vào vùng đệm (staging area). Tiếp theo chỉ cần chạy lệnh `git commit` là có thể commit thay đổi này.

Nhưng trước đó, hãy thử thực hiện một thay đổi nhỏ đối với `README.md`.

<!-- scripts.linter.preprocess.fix_details off -->

```console
$ vim README.md # Sửa đại một chút nội dung
$ git status
On branch master

No commits yet

Changes to be committed:
  (use "git rm --cached <file>..." to unstage)

        new file:   README.md

Changes not staged for commit:
  (use "git add <file>..." to update what will be committed)
  (use "git restore -- <file>..." to discard changes in working directory)

        modified:   README.md
```

<!-- scripts.linter.preprocess.fix_details on -->

Bạn sẽ thấy `README.md` đồng thời nằm ở cả vùng đệm (staged) và ngoài vùng đệm (unstaged). Thực tế, trạng thái vùng đệm áp dụng cho các **thay đổi**, chứ không phải tệp, vì vậy thay đổi trước đó đối với `README.md` đã được đưa vào vùng đệm, còn thay đổi sau đó thì chưa. Nếu chạy lệnh `git commit` vào lúc này, chỉ những thay đổi nằm trong vùng đệm mới được commit, còn những thay đổi chưa nằm trong vùng đệm sẽ không được commit.

Git đã đưa ra một gợi ý: chạy `git add README.md` là có thể đưa các thay đổi chưa nằm trong vùng đệm vào vùng đệm.

???+ note "Đưa tất cả thay đổi vào vùng đệm trong một lần"
    Lệnh `git add` sẽ đưa các thay đổi của tệp được chỉ định vào vùng đệm.
    
    Trong đa số trường hợp, người dùng mong muốn đưa tất cả thay đổi vào vùng đệm trong một lần, khi đó có thể dùng lệnh `git add -A`. Lệnh này sẽ đưa tất cả thay đổi (bao gồm cả các tệp chưa được theo dõi phiên bản, không bao gồm các tệp bị bỏ qua) vào vùng đệm.
    
    Nếu chỉ muốn cập nhật các tệp đã được theo dõi phiên bản mà không thêm các tệp chưa được theo dõi vào vùng đệm, có thể sử dụng `git add -u`.

???+ note "Bỏ qua tệp"
    Đôi khi chúng ta không muốn đưa một số tệp (như tệp thực thi, v.v.) vào theo dõi phiên bản. Khi đó, bạn có thể tạo tệp `.gitignore` ở thư mục gốc của kho lưu trữ và ghi tên những tệp muốn bỏ qua vào trong tệp đó. Git sẽ không đưa những tệp này vào theo dõi phiên bản.
    
    Ví dụ, `*.exe` sẽ tự động bỏ qua tất cả các tệp có phần mở rộng `.exe` trong kho lưu trữ.

Bây giờ hãy thêm các tệp chưa nằm trong vùng đệm vào vùng đệm và commit tất cả các thay đổi cùng lúc.

```console
$ git add README.md
$ git commit # Tiếp theo trình soạn thảo sẽ bật lên, bạn cần viết thông điệp commit
[master (root-commit) f992763] initial commit
 1 file changed, 2 insertions(+)
 create mode 100644 README.md
```

Bây giờ hãy chú ý quan sát thông tin của lần commit này.

`master` biểu thị hiện đang ở trên nhánh `master` (vấn đề về nhánh sẽ được giới thiệu chi tiết ở phần sau), `f992763` biểu thị những ký tự đầu của mã kiểm tra SHA-1 của lần commit này, và phía sau là thông điệp của lần commit này.

Cần đặc biệt chú ý đến mã kiểm tra SHA-1 ở đây: mỗi mã kiểm tra tương ứng với một ảnh chụp nhanh (snapshot) của kho lưu trữ tại một thời điểm nào đó. Nhờ đặc tính này, chúng ta có thể truy cập ảnh chụp nhanh của kho lưu trữ tại một thời điểm trong lịch sử và thực hiện thay đổi trên ảnh chụp nhanh đó.

Hai dòng tiếp theo mô tả chi tiết các thay đổi tệp liên quan đến lần cập nhật này.

Ngoài ra, các tham số sau có thể giúp đơn giản hóa việc commit:

-   `-a`: Trước khi commit, đưa thay đổi của tất cả các tệp đã được theo dõi vào vùng đệm. Lưu ý rằng các tệp chưa được theo dõi (tệp mới tạo) sẽ không tự động được thêm vào vùng đệm mà cần dùng lệnh `git add` để thêm thủ công.
-   `-m`: Theo sau tham số này là thông điệp commit, biểu thị việc commit lần thay đổi này với thông điệp đó. Ví dụ `git commit -m "fix: typo"` sẽ tạo một commit có tiêu đề là `fix: typo`.

### Xem lịch sử commit

Sử dụng lệnh `git log` để xem lịch sử commit của kho lưu trữ.

Có thể thấy, lịch sử commit ghi lại mã kiểm tra SHA-1, tác giả commit, thời gian commit và thông điệp commit của mỗi lần commit.

```console
$ git log
commit ae9dd3768a405b348bc6170c7acb8b6cb5fe333e (HEAD -> master)
Author: OI Wiki <oi-wiki@example.com>
Date:   Sun Sep 13 00:30:18 2020 +0800

    feat: update README.md

commit f99276362a3c260d439364c505a7a06859f34bf9
Author: OI Wiki <oi-wiki@example.com>
Date:   Sun Sep 13 00:06:07 2020 +0800

    initial commit
```

## Quản lý nhánh

Tại sao trong quản lý phiên bản lại cần quản lý nhánh (branch)? Câu trả lời chủ yếu có hai điểm:

1.  Sửa đổi trực tiếp trên nhánh chính không chỉ làm lịch sử trở nên lộn xộn mà còn có thể gây ra những hậu quả nguy hiểm.
2.  Thông qua nhánh, chúng ta có thể tập trung vào công việc hiện tại. Nếu cần hoàn thành hai công việc khác nhau, chỉ cần mở hai nhánh là được, công việc giữa hai nhánh không làm ảnh hưởng lẫn nhau.

Trong Git, nói một cách đơn giản, nhánh chính là một con trỏ trỏ tới một ảnh chụp nhanh nào đó. Mỗi khi commit, Git sẽ tạo một ảnh chụp nhanh cho lần commit đó và di chuyển con trỏ của nhánh hiện tại tới ảnh chụp nhanh đó.

Ngoài ra còn có một con trỏ `HEAD`, nó trỏ tới nhánh hiện tại đang đứng.

Nói một cách đơn giản, chuyển nhánh chính là đổi con trỏ `HEAD` sang trỏ tới một nhánh khác. Trong quá trình này, Git sẽ tự động hoàn tất việc cập nhật tệp sao cho trạng thái của kho lưu trữ sau khi chuyển nhánh khớp với ảnh chụp nhanh mà nhánh đích trỏ tới.

### Tạo nhánh

Dùng lệnh `git branch` để tạo nhánh, lệnh `git switch` để chuyển nhánh, và lệnh `git switch -c` để tạo nhánh mới và chuyển ngay sang nhánh mới đó.

```console
$ git switch -c dev # Tạo một nhánh mới tên là dev và chuyển nhánh hiện tại sang dev
Switched to branch 'dev'
$ git branch # Xem danh sách nhánh
  master
* dev
```

Dấu sao phía trước `dev` đại diện cho nhánh hiện tại của kho lưu trữ là `dev`; các thay đổi tiếp theo đối với kho lưu trữ này sẽ được ghi lại trên nhánh này.

Hãy thử tạo một tệp mới `aplusb.cpp`.

```console
$ vim aplusb.cpp
$ git add aplusb.cpp
$ git commit -m "feat: add A+B Problem code"
[dev 5da093b] feat: add A+B Problem code
 1 file changed, 7 insertions(+)
 create mode 100644 aplusb.cpp
```

Bây giờ chuyển về nhánh `master`, lúc này trong thư mục không còn `aplusb.cpp` nữa, mọi thứ đều quay trở lại trạng thái khi mới tạo nhánh `dev`. Lúc này có thể tiếp tục hoàn thành các công việc khác trên nhánh `master`.

```console
$ git switch master
Switched to branch 'master'
$ vim README.md # Sửa một chút nội dung README
$ git commit -a -m "feat: update README.md"
[master 5ca15f0] feat: update README.md
 1 file changed, 1 insertion(+), 1 deletion(-)
```

Dưới đây dùng một hình vẽ để giải thích quá trình thao tác vừa rồi.

![](./images/git1.svg)

Nhánh `master` được tô đỏ, biểu thị rằng sau mấy thao tác này, nó là nhánh hiện tại (tức là vị trí mà HEAD trỏ tới).

-   Ban đầu, `master` trỏ tới ảnh chụp nhanh `ae9dd37`.
-   Tiếp theo, tại vị trí của `master`, tạo một nhánh mới là `dev`; nhánh này ban đầu trỏ tới cùng vị trí với `master`.
-   Thực hiện một số thay đổi trên nhánh `dev` (tạo `aplusb.cpp`) và thực hiện một lần commit; sau lần commit này, nhánh `dev` trỏ tới ảnh chụp nhanh `5da093b`.
-   Sau khi chuyển về nhánh `master`, vì nhánh `master` vẫn trỏ tới `ae9dd37` và chưa tạo `aplusb.cpp`, nên trong kho lưu trữ không có tệp này.
-   Tiếp theo thực hiện thay đổi trên nhánh `master` (cập nhật `README.md`) và thực hiện một lần commit; nhánh `master` trỏ tới ảnh chụp nhanh `5ca15f0`.

### Hợp nhất nhánh

Khi công việc trên một nhánh đã hoàn thành, có thể hợp nhất (merge) những công việc này sang một nhánh khác.

Tiếp tục ví dụ trên, công việc trên nhánh `dev` đã hoàn thành; thông qua lệnh `git merge`, có thể hợp nhất nhánh này vào nhánh hiện tại (`master`):

```console
$ git merge dev
Merge made by the 'recursive' strategy.
 aplusb.cpp | 7 +++++++
 1 file changed, 7 insertions(+)
 create mode 100644 aplusb.cpp
```

![](./images/git2.svg)

Quá trình hợp nhất này cụ thể được thực hiện như thế nào?

Trước khi hợp nhất, `master` trỏ tới `5ca15f0`, còn `dev` trỏ tới `5da093b`; hai trạng thái này không nằm trên cùng một chuỗi.

Git sẽ tìm tổ tiên chung gần nhất của hai trạng thái này (trong hình trên là `ae9dd37`), và hợp nhất ba ảnh chụp nhanh này lại. Kết quả hợp nhất của ba ảnh chụp nhanh trở thành một ảnh chụp nhanh mới, và nhánh hiện tại sẽ trỏ tới ảnh chụp nhanh này.

Bản thân quá trình hợp nhất cũng là một lần commit, nhưng khác với commit thông thường ở chỗ commit hợp nhất (merge commit) có nhiều hơn một commit tiền nhiệm; nó là kết quả sau khi hợp nhất nhiều trạng thái commit.

Sau khi hợp nhất xong, nhánh `dev` đã hoàn thành sứ mệnh của nó; lúc này có thể dùng lệnh sau để xóa nhánh `dev`:

```console
$ git branch -d dev # Đối với nhánh chưa được hợp nhất, có thể dùng tham số -D để buộc xóa
```

Tuy nhiên, quá trình hợp nhất không phải lúc nào cũng suôn sẻ như vậy; trong một số trường hợp, quá trình hợp nhất có thể xảy ra xung đột, vấn đề này sẽ được nói đến ngay sau đây.

### Giải quyết xung đột hợp nhất

Nếu trên hai nhánh có những thay đổi khác nhau đối với cùng một phần của cùng một tệp, Git sẽ không thể tự động hợp nhất hai nhánh này, tức là đã xảy ra xung đột hợp nhất (merge conflict).

Tiếp nối ví dụ trên, giả sử trên nền tảng nhánh `master` đã hợp nhất, bạn mở thêm một nhánh `readme-refactor` mới để chuẩn bị viết lại tệp README. Nhưng do một chút sơ suất, bạn lại đồng thời sửa đổi tệp README ở cả nhánh `readme-refactor` và nhánh `master`.

Ban đầu tệp README như sau:

```markdown
# This is a test repo.

This repo includes some c++ codes.
```

Tệp README trên nhánh `readme-refactor` như sau:

```markdown
# Code Library

This repo includes some c++ codes.
```

Tệp README trên nhánh `master` như sau:

```markdown
# This is a code library.

This repo includes some c++ codes.
```

Lúc này chạy lệnh `git merge readme-refactor`, Git báo xuất hiện xung đột hợp nhất.

Chạy thử lệnh `git status` để xem những tệp nào đã gây ra xung đột.

<!-- scripts.linter.preprocess.fix_details off -->

```console
$ git status
On branch master
You have unmerged paths.
  (fix conflicts and run "git commit")

Unmerged paths:
  (use "git add <file>..." to mark resolution)

    both modified:      README.md

no changes added to commit (use "git add" and/or "git commit -a")
```

<!-- scripts.linter.preprocess.fix_details on -->

Làm thế nào để giải quyết xung đột? Đối với mỗi tệp xảy ra xung đột hợp nhất, Git đều sẽ thêm các dấu đánh dấu giải quyết xung đột tiêu chuẩn vào trong tệp đó. Ví dụ như tệp `README.md` trong ví dụ này, khi mở ra nó có dạng như thế này:

```markdown
<<<<<< HEAD
# This is a code library.
======
# Code Library
>>>>>> readme-refactor

This repo includes some c++ codes.
```

`======` đóng vai trò là đường phân cách ngăn đôi nội dung của hai nhánh; phần nằm giữa dấu `<<<<<< HEAD` và `======` là nội dung của con trỏ HEAD (nhánh `master`), còn phần nằm giữa `======` và dấu `>>>>>> readme-refactor` là nội dung của nhánh `readme-refactor`.

Chỉnh sửa văn bản để xử lý xung đột, xóa các dấu đánh dấu xung đột này đi, lưu tệp lại, đưa các tệp này vào vùng đệm rồi commit là có thể giải quyết được xung đột hợp nhất.

```console
$ git add README.md # Đưa tệp bị xung đột vào vùng đệm
$ git commit
[master fe92c6b] Merge branch readme-refactor into master
```

### Các phương thức hợp nhất khác

Theo mặc định, Git sử dụng phương thức Merge (hợp nhất) để hợp nhất hai nhánh. Khi dùng phương thức này để gộp nhánh B vào nhánh A, toàn bộ các commit của nhánh B sẽ được gộp vào lịch sử commit của nhánh A.

Ngoài ra, Git còn cung cấp hai phương thức hợp nhất nhánh khác: Squash (nén) và Rebase (tái cơ sở).

#### Squash (nén)

Khi dùng phương thức Squash để gộp nhánh B vào nhánh A, toàn bộ các thay đổi trên nhánh B sẽ được gộp thành một commit duy nhất để đưa vào nhánh A.

Thêm tham số `--squash` vào `git merge` là có thể hợp nhất nhánh bằng phương thức Squash.

```console
$ git merge <branch> --squash
```

Lưu ý, sau khi chạy lệnh trên, Git chỉ lưu toàn bộ thay đổi của nhánh B vào vùng đệm của nhánh A; tiếp theo vẫn cần chạy một lệnh `git commit` để hoàn tất công việc hợp nhất.

Hợp nhất bằng phương thức Squash có thể làm gọn lịch sử commit, nhưng sẽ làm mất thông tin của từng commit riêng lẻ (tác giả, thay đổi, v.v.), chỉ giữ lại thông tin được gộp thành một thể thống nhất (tác giả của từng commit sẽ được liệt kê trong thông điệp commit dưới dạng "Co-authored-by"). Tuy nhiên, nếu thực hiện Squash and Merge trên GitHub, toàn bộ thông tin gốc đều có thể xem lại trong Pull Request.

#### Rebase (tái cơ sở)

Khi dùng phương thức Rebase để gộp nhánh B vào nhánh A, từng commit trên nhánh B sẽ được thêm lần lượt vào nhánh A, thay vì tạo một commit hợp nhất để gộp nội dung hai nhánh như phương thức Merge[^note2].

Đầu tiên, chuyển sang nhánh B, sau đó rebase nhánh B lên nhánh A:

```console
$ git checkout B
$ git rebase A
```

Bây giờ chuyển về nhánh A, chạy lại một lệnh `git merge` là có thể hoàn tất việc hợp nhất nội dung của nhánh B vào nhánh A.

```console
$ git checkout A
$ git merge B
```

Sử dụng Rebase để hoàn tất hợp nhất có thể làm cho lịch sử commit trở nên tuyến tính; trong những tình huống phù hợp, sử dụng Rebase đúng cách có thể đạt hiệu quả tốt hơn Merge. Nhưng làm như vậy sẽ thay đổi lịch sử commit; khi thực hiện Rebase cũng như khi thực hiện các thao tác hợp nhất liên quan sau Rebase, khả năng xảy ra xung đột đều tăng lên, và nếu thao tác không đúng cách ngược lại có thể làm cho lịch sử commit trở nên rối rắm. Do đó, nếu chưa hiểu rõ về thao tác Rebase thì không khuyến nghị sử dụng.

## Quản lý kho lưu trữ từ xa

Sau khi hoàn thành các thay đổi ở máy cục bộ, bạn có thể sẽ cần đẩy những thay đổi này lên các nền tảng lưu trữ kho lưu trữ Git như GitHub. Các kho lưu trữ được lưu trữ trên những nền tảng này thuộc phạm vi kho lưu trữ từ xa (remote repository) — bạn có thể lấy thông tin từ các kho lưu trữ này và cũng có thể đẩy những thay đổi bạn thực hiện lên kho lưu trữ từ xa. Việc cộng tác với người khác thường không thể tách rời kho lưu trữ từ xa, vì vậy học cách quản lý kho lưu trữ từ xa là rất cần thiết.

### Xem kho lưu trữ từ xa

Sử dụng lệnh `git remote` để xem danh sách các kho lưu trữ từ xa của kho lưu trữ hiện tại.

Nếu kho lưu trữ hiện tại được clone về, thì hẳn sẽ có một kho lưu trữ từ xa tên là `origin`, liên kết của nó chính là liên kết được dùng khi clone.

```console
$ git remote
origin
```

Nếu muốn xem thông tin chi tiết của một kho lưu trữ từ xa nào đó, có thể thao tác như sau:

```console
$ git remote show origin
* remote origin
  Fetch URL: git@github.com:OI-wiki/OI-wiki.git
  Push  URL: git@github.com:OI-wiki/OI-wiki.git
  HEAD branch: master
  Remote branches:
    git             tracked
    master          tracked
  ...
```

### Cấu hình kho lưu trữ từ xa

Chạy lệnh `git remote add <name> <url>` để thêm một kho lưu trữ từ xa có tên là `name` và liên kết là `url`.

Chạy `git remote rename <oldname> <newname>` để đổi tên kho lưu trữ từ xa có tên `oldname` thành `newname`.

Chạy `git remote rm <name>` để xóa kho lưu trữ từ xa có tên là `name`.

Chạy `git remote get-url <name>` để xem liên kết của kho lưu trữ từ xa có tên là `name`.

Chạy `git remote set-url <name> <newurl>` để đổi liên kết của kho lưu trữ từ xa có tên là `name` thành `newurl`.

### Lấy thay đổi từ kho lưu trữ từ xa

Trên kho lưu trữ từ xa, người khác có thể đã đẩy một số thay đổi lên; chạy lệnh `git fetch` có thể lấy những thay đổi này về máy cục bộ.

```console
$ git fetch <remote-name> # Lấy các thay đổi của <remote-name>
```

Cần lưu ý rằng lệnh `git fetch` chỉ lấy các thay đổi của kho lưu trữ từ xa về mà không hợp nhất những thay đổi này vào kho lưu trữ cục bộ. Nếu cần hợp nhất những thay đổi này, có thể dùng lệnh `git pull`. Theo mặc định, `git pull` tương đương với `git fetch` sau đó `git merge FETCH_HEAD`.

```console
$ git pull <remote-name> <branch> # Lấy các thay đổi của <remote-name>, sau đó hợp nhất những thay đổi này vào HEAD
```

### Đẩy thay đổi lên kho lưu trữ từ xa

Sau khi bạn hoàn thành một số thay đổi, sử dụng lệnh `git push` có thể đẩy những thay đổi này lên kho lưu trữ từ xa.

```console
$ git push <remote> <from>:<to> # Đẩy các thay đổi của nhánh <from> cục bộ lên nhánh <to> của <remote>
```

Tùy theo yêu cầu của kho lưu trữ từ xa, bạn có thể được yêu cầu nhập tên người dùng và mật khẩu của tài khoản kho lưu trữ từ xa.

Lưu ý, để đẩy thay đổi thành công cần thỏa mãn hai điều kiện: bạn có quyền ghi vào kho lưu trữ (nhánh) này, và nhánh này của bạn mới hơn nhánh tương ứng trên kho lưu trữ từ xa (có thể hiểu là trong khoảng thời gian bạn thực hiện thay đổi không có ai khác đẩy thay đổi lên). Khi nhánh từ xa có những thay đổi mới mà nhánh hiện tại chưa có, bạn có thể chạy lệnh `git pull` để hoàn tất hợp nhất rồi mới đẩy lên.

Nếu cần buộc đẩy các thay đổi của nhánh cục bộ lên kho lưu trữ từ xa, có thể thêm tham số `-f`. Lúc này **lịch sử commit của kho lưu trữ từ xa sẽ bị ghi đè bởi lịch sử commit cục bộ**, do đó lệnh này nên được sử dụng cẩn thận. Một lựa chọn tốt hơn là sử dụng tham số `--force-with-lease`; tham số này chỉ ghi đè khi kho lưu trữ từ xa không có cập nhật mới. Cần lưu ý rằng "cập nhật" ở đây được tính so với lần fetch gần nhất; nếu có sử dụng tính năng Auto Fetch do VS Code cung cấp, có thể bạn sẽ không chú ý tới cập nhật mới và khiến `--force-with-lease` trở nên nguy hiểm tương tự như `-f`.

### Theo dõi nhánh từ xa

Bằng cách thiết lập một nhánh cục bộ theo dõi (track) một nhánh từ xa, bạn có thể dễ dàng xem sự khác biệt giữa nhánh cục bộ và nhánh từ xa, đồng thời đơn giản hóa các thao tác khi tương tác với nhánh từ xa.

Trước khi bắt đầu theo dõi, bạn cần chạy `git fetch <remote-name>` để lấy thông tin của kho lưu trữ từ xa về máy cục bộ.

Tiếp theo chạy `git switch <remote-branch>`, Git sẽ tự động tạo nhánh mới có tên `<remote-branch>` ở máy cục bộ và thiết lập nhánh đó tự động theo dõi nhánh từ xa tương ứng.

???+ note "Note"
    Cần lưu ý rằng chỉ khi ở máy cục bộ chưa tồn tại nhánh đó và có đúng một nhánh từ xa có tên khớp với nhánh đó thì Git mới tự động tạo nhánh này và thiết lập cho nó theo dõi nhánh từ xa tương ứng.

Lúc này chạy lệnh `git status`, Git sẽ thông báo sự khác biệt giữa nhánh hiện tại và nhánh từ xa.

Vì đã thiết lập nhánh từ xa mà nhánh cục bộ theo dõi, lệnh đẩy lên nhánh từ xa cũng được đơn giản hóa. Chỉ cần chạy lệnh `git push`, các thay đổi được thực hiện trên nhánh cục bộ sẽ được đẩy tới nhánh từ xa mà nó theo dõi.

Đối với nhánh đã có sẵn ở máy cục bộ, việc thiết lập nhánh theo dõi từ xa tương ứng cho nó cũng rất dễ dàng. Chỉ cần chạy `git branch -u <remote-name>/<remote-branch>` tại nhánh hiện tại là có thể thiết lập nhánh cục bộ hiện tại theo dõi nhánh từ xa `<remote-name>/<remote-branch>`.

### Sử dụng kết nối ssh

So với HTTP(S), sử dụng ssh để kết nối tới kho lưu trữ từ xa thuận tiện và an toàn hơn.

Trước khi sử dụng ssh để kết nối tới kho lưu trữ từ xa, bạn cần thêm khóa ssh ở máy cục bộ trước. Tiếp theo cần tải **khóa công khai (public key)** của khóa ssh vừa thêm ở máy cục bộ lên tài khoản kho lưu trữ từ xa.

Xét thấy bài viết này chủ yếu cung cấp hướng dẫn sử dụng Git cho các cộng tác viên của **OI Wiki**, ở đây xin đưa trực tiếp [hướng dẫn do GitHub Docs cung cấp](https://docs.github.com/cn/github/authenticating-to-github/connecting-to-github-with-ssh) để bạn đọc tham khảo.

Sau khi hoàn tất các bước trên, bạn đã có thể kết nối tới kho lưu trữ từ xa qua ssh. Dưới đây là một lệnh clone kho lưu trữ **OI Wiki** thông qua kết nối ssh:

```console
$ git clone git@github.com:OI-wiki/OI-wiki.git
```

Quá trình đẩy thay đổi lên kho lưu trữ từ xa tương tự như khi dùng kết nối HTTP(S). Nhưng sử dụng kết nối ssh có thể bỏ qua bước xác thực tên tài khoản và mật khẩu của kho lưu trữ từ xa.

## Git GUI Tools

Đối với những bạn chưa quen với dòng lệnh, độ khó khi làm quen với Git thuần dòng lệnh có thể hơi cao, còn việc nhờ đến công cụ GUI có thể giảm bớt độ khó khi tiếp cận Git ở một mức độ nhất định. Ngoài ra, trải nghiệm xem diff và log trên công cụ GUI cũng tốt hơn so với dòng lệnh.

Bản thân Git có đi kèm GUI, và trên thị trường cũng có rất nhiều công cụ Git GUI xuất sắc, ví dụ như TortoiseGit[^note3] dành cho người dùng Windows, Sourcetree[^note4] hỗ trợ Windows và Mac, v.v.

Ở đây xin giới thiệu ngắn gọn cách sử dụng TortoiseGit. Sau khi tải xuống và cài đặt TortoiseGit, trong thư mục của kho lưu trữ cục bộ, nhấp chuột phải, bạn sẽ thấy các tính năng của Git trong menu chuột phải.

![TortoiseGit Example](images/git11.png)

Cách sử dụng chi tiết xin không trình bày thêm ở đây; bạn có thể tham khảo tài liệu hướng dẫn trên trang chủ hoặc tự tìm hiểu qua công cụ tìm kiếm, ví dụ như [TortoiseGit Manual](https://tortoisegit.org/docs/tortoisegit/index.html).

Nhiều công cụ GUI có hỗ trợ tiếng Trung chính thức, ví dụ như Git Desktop cũng như TortoiseGit. Tuy nhiên vẫn sẽ có một số bản dịch trông hơi gượng gạo, nên khuyến nghị sử dụng phiên bản tiếng Anh.

## Liên kết ngoài

-   [Git Reference](https://git-scm.com/docs)
-   [Pro Git Book](https://git-scm.com/book/zh/v2)
-   [Learn Git Branching](https://learngitbranching.js.org/)

## Tài liệu tham khảo và chú thích

[^note1]: Thực tế Git còn có một tệp cấu hình chung áp dụng cho mọi người dùng trên hệ thống và mọi kho lưu trữ trên hệ thống; tệp cấu hình này có phạm vi bao phủ rộng nhất, cấp độ cao hơn tệp cấu hình người dùng. Vì cấu hình này ít được sử dụng trong thực tế nên không trình bày thêm ở đây.

[^note2]: [Pro Git Book](https://git-scm.com/book/zh/v2/Git-%E5%88%86%E6%94%AF-%E5%8F%98%E5%9F%BA) có cung cấp sơ đồ trực quan hóa quá trình Rebase, nhờ vào hình ảnh bạn đọc có thể hiểu rõ hơn cơ chế của Rebase.

[^note3]: [TortoiseGit](https://tortoisegit.org/)

[^note4]: [Sourcetree](https://www.sourcetreeapp.com/)
