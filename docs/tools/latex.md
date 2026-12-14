## Giới thiệu

### LaTeX là gì

LaTeX (đọc là /ˈlɑːtɛx/ hoặc /ˈleɪtɛx/) là một hệ thống sắp chữ giúp tài liệu của bạn trông chuyên nghiệp hơn, chứ không phải là một trình xử lý văn bản. Nó đặc biệt phù hợp để xử lý các tài liệu có dung lượng dài, cấu trúc chặt chẽ và rất mạnh trong việc trình bày công thức toán học. Đây là phần mềm miễn phí và hoạt động trên hầu hết các hệ điều hành.

LaTeX được xây dựng dựa trên TeX (hệ thống sắp chữ do Donald Knuth thiết kế vào năm 1978 cho việc sắp chữ kỹ thuật số). TeX là một ngôn ngữ bậc thấp mà máy tính có thể xử lý, nhưng hầu hết mọi người thấy nó rất khó sử dụng. LaTeX được thiết kế chính nhằm giúp nó trở nên dễ dùng hơn. Phiên bản LaTeX hiện tại là LaTeX 2e.

Nếu bạn đã quen sử dụng Microsoft Office Word để xử lý tài liệu, bạn sẽ thấy cách làm việc của LaTeX khá lạ lẫm. Word là trình soạn thảo điển hình theo kiểu "WYSIWYG" (What You See Is What You Get — thấy gì được nấy), bạn có thể xem ngay hiệu ứng dàn trang cuối cùng trong lúc biên soạn tài liệu. Nhưng khi dùng LaTeX, bạn không thể xem trực tiếp kết quả cuối cùng một cách thuận tiện như vậy, điều này giúp bạn tập trung vào nội dung thay vì chỉnh sửa hình thức bên ngoài.

Tài liệu LaTeX là các tệp văn bản thuần túy có phần mở rộng `.tex`, có thể chỉnh sửa bằng bất kỳ trình soạn thảo văn bản nào, chẳng hạn như Notepad, nhưng với đa số mọi người, một trình soạn thảo LaTeX phù hợp sẽ giúp việc soạn thảo nhẹ nhàng hơn nhiều. Khi soạn thảo, bạn có thể đánh dấu cấu trúc tài liệu. Sau khi hoàn thành, bạn có thể biên dịch — tức là chuyển đổi nó sang một định dạng tài liệu khác. Nó hỗ trợ nhiều định dạng, nhưng phổ biến nhất là định dạng tài liệu PDF.

### Trước khi bắt đầu

Dưới đây là các ký hiệu được sử dụng trong bài viết này:

-   Thao tác bạn cần thực hiện sẽ được đánh dấu bằng mũi tên $\rightarrow$;
-   Các ký tự bạn nhập sẽ được đặt trong khối mã (code block);
-   Tên các lệnh menu và nút bấm sẽ được đánh dấu **in đậm**.

### Một số khái niệm

Nếu cần soạn thảo tài liệu LaTeX, bạn cần cài đặt một "bản phân phối" (distribution). Các bản phân phối phổ biến gồm [TeX Live](http://tug.org/texlive/), [MikTeX](https://miktex.org/) và MacTeX dành cho người dùng macOS (thực chất là phiên bản TeX Live trên macOS); còn [CTeX](http://www.ctex.org/) hiện nay không được khuyến khích sử dụng. TeX Live và MacTeX đi kèm hầu hết mọi gói mở rộng (package) của LaTeX; trong khi MikTeX chỉ đi kèm một số lượng nhỏ các gói thiết yếu, các gói khác sẽ được cài đặt khi cần.

Cả TeX Live và MikTeX đều đi kèm trình soạn thảo TeXworks; bạn cũng có thể cài đặt trình soạn thảo TeXstudio với nhiều tính năng hơn, hoặc tự cấu hình các trình soạn thảo như Visual Studio Code hay Notepad++. Trình soạn thảo được sử dụng trong bài viết này là TeXworks chạy trên Windows 7.

Phần lớn các bản phân phối đều đi kèm nhiều engine, như pdfTeX và XeTeX. Đối với người dùng có nhu cầu soạn thảo chữ Hán hoặc ký tự Unicode, nên dùng XeTeX để có hỗ trợ Unicode.

TeX có nhiều định dạng (format), như Plain TeX và LaTeX. Hiện nay thường sử dụng định dạng LaTeX. Do đó, bạn cần sử dụng engine được đóng gói cùng định dạng bạn dùng. Ví dụ với pdfTeX bạn cần dùng pdfLaTeX, còn với XeTeX là XeLaTeX.

Đọc thêm: [Giới thiệu về engine, định dạng và bản phân phối TeX](https://liam.page/2018/11/26/introduction-to-TeX-engine-format-and-distribution/).

### Cấu hình môi trường

Đối với người dùng Windows, bạn cần tải TeX Live hoặc MikTeX. Người dùng tại Trung Quốc có thể sử dụng [Trạm gương TUNA của Đại học Thanh Hoa](https://mirrors.tuna.tsinghua.edu.cn/), nhấn nút "获取下载链接" (Lấy liên kết tải xuống) ở bên phải trang, rồi chọn "TeX 排版系统" dưới thẻ "应用软件" để tải bộ cài TeX Live hoặc MikTeX; trong đó bộ cài TeX Live là một tệp ISO, cần mount ra và chạy `install-tl-advanced.bat` với quyền quản trị viên.

Đối với người dùng macOS, trạm gương TUNA của Đại học Thanh Hoa cũng cung cấp bộ cài MacTeX và MikTeX phiên bản macOS.

Đối với người dùng Linux, nếu dùng TeX Live, cũng tải tệp ISO về và chạy script `install-tl`; nếu dùng MikTeX, hãy cài đặt theo [tài liệu chính thức](https://miktex.org/download#unx).

## Cấu trúc tài liệu

### Các yếu tố cơ bản

$\rightarrow$ Mở TeXworks.

Trình soạn thảo sẽ tự động mở một tài liệu mới.

$\rightarrow$ Vào menu **Format**, chọn **Line Numbers**.

Số dòng không phải là yếu tố bắt buộc, nhưng nó giúp bạn đối chiếu mã nguồn với thông tin hiển thị trên màn hình để tìm lỗi.

$\rightarrow$ Vào menu **Format**, chọn **Syntax Coloring**, sau đó chọn **LaTeX**.

Tô màu cú pháp sẽ làm nổi bật mã nguồn, giúp mã dễ đọc hơn.

$\rightarrow$ Nhập đoạn văn bản sau:

```tex
\documentclass[a4paper, 12pt]{article}

\begin{document}
  A sentence of text.
\end{document}
```

Lệnh `\documentclass` phải xuất hiện ở đầu mỗi tài liệu LaTeX. Văn bản trong cặp dấu ngoặc nhọn chỉ định loại tài liệu. Loại tài liệu **article** phù hợp với các bài viết ngắn, chẳng hạn bài báo tạp chí và báo cáo ngắn. Các loại tài liệu khác bao gồm **report** (phù hợp với tài liệu dài có nhiều chương, như luận văn tiến sĩ), **proc** (kỷ yếu hội nghị), **book** và **beamer**. Văn bản trong cặp dấu ngoặc vuông chỉ định một số tùy chọn — trong ví dụ trên, nó thiết lập khổ giấy là A4 và cỡ chữ chính là 12pt.

Cặp lệnh `\begin{document}` và `\end{document}` bao bọc nội dung văn bản của bạn. Mọi nội dung nằm trước `\begin{document}` được coi là phần khai báo đầu trang (preamble), ảnh hưởng đến toàn bộ tài liệu. Mọi nội dung nằm sau `\end{document}` sẽ bị bỏ qua.

Dòng trống không bắt buộc, nhưng nó giúp các tài liệu dài dễ đọc hơn.

$\rightarrow$ Nhấn nút **Save**; $\rightarrow$ Tạo một thư mục mới tên là **LaTeX course** trong **Libraries>Documents**; $\rightarrow$ Đặt tên tài liệu là **Doc1** và lưu dưới dạng **TeX document** vào thư mục này.

Đặt các tài liệu LaTeX khác nhau vào các thư mục riêng biệt và kết hợp nhiều tệp khi biên dịch là một thói quen tốt.

$\rightarrow$ Đảm bảo menu typeset được đặt là **xeLaTeX**. $\rightarrow$ Nhấn nút **Typeset**.

Lúc này tệp mã nguồn của bạn sẽ được chuyển đổi thành tài liệu PDF, quá trình này mất một khoảng thời gian. Sau khi biên dịch xong, trình xem PDF của TeXworks sẽ tự mở và hiển thị tệp vừa tạo. Tệp PDF được tự động lưu cùng thư mục với tài liệu TeX.

### Xử lý sự cố

Nếu tài liệu của bạn có lỗi khiến TeXworks không thể tạo tệp PDF, nút **Typeset** sẽ biến thành dấu chéo đỏ và phần đầu ra terminal ở phía dưới sẽ giữ nguyên trạng thái mở rộng. Khi đó:

$\rightarrow$ Nhấn nút **Abort typesetting**. $\rightarrow$ Đọc nội dung đầu ra ở terminal, dòng cuối cùng có thể cho biết số dòng xảy ra lỗi. $\rightarrow$ Tìm dòng tương ứng trong tài liệu và sửa lỗi. $\rightarrow$ Nhấn lại nút **Typeset** để thử biên dịch lại mã nguồn.

### Thêm tiêu đề tài liệu

Lệnh `\maketitle` dùng để tạo tiêu đề cho tài liệu. Bạn cần chỉ định tiêu đề của tài liệu. Nếu không chỉ định ngày tháng, thời gian hiện tại sẽ được dùng; phần tác giả là tùy chọn.

$\rightarrow$ Ngay sau lệnh `\begin{document}`, nhập nội dung sau:

```tex
\title{My First Document}
\author{My Name}
\date{\today}
\maketitle
```

Tài liệu của bạn bây giờ sẽ trông như sau:

```tex
\documentclass[a4paper, 12pt]{article}

\begin{document}
  \title{My First Document}
  \author{My Name}
  \date{\today}
  \maketitle

  A sentence of text.
\end{document}
```

$\rightarrow$ Nhấn nút **Typeset**, kiểm tra tài liệu PDF được tạo ra.

Lưu ý quan trọng:

-   `\today` là lệnh chèn thời gian hiện tại. Bạn cũng có thể nhập một mốc thời gian khác, ví dụ `\date{November 2013}`.
-   Phần nội dung chính của tài liệu **article** sẽ được dàn trang ngay sau tiêu đề trên cùng một trang. Còn **report** sẽ đặt tiêu đề thành một trang riêng.

### Chương và mục

Nếu cần, bạn có thể chia tài liệu thành các Chương (Chapters), Mục (Sections) và Tiểu mục (Subsections). Các lệnh phân mục sau áp dụng cho loại tài liệu **article**:

-   `\section{...}`
-   `\subsection{...}`
-   `\subsubsection{...}`
-   `\paragraph{...}`
-   `\subparagraph{...}`

Văn bản trong ngoặc nhọn biểu thị tiêu đề của mục. Với các loại tài liệu **report** và **book**, chúng ta còn có lệnh `\chapter{...}`.

$\rightarrow$ Thay thế "A sentence of text." bằng đoạn văn bản sau:

```tex
--8<-- "docs/tools/images/latex-for-beginners-1.tex:sections"
```

Tài liệu của bạn sẽ trở thành:

```tex
--8<-- "docs/tools/images/latex-for-beginners-1.tex:preamble"

--8<-- "docs/tools/images/latex-for-beginners-1.tex:header"

--8<-- "docs/tools/images/latex-for-beginners-1.tex:sections"
--8<-- "docs/tools/images/latex-for-beginners-1.tex:ending"
```

$\rightarrow$ Nhấn nút **Typeset**, kiểm tra tài liệu PDF. Kết quả sẽ trông như thế này:

![Hiệu ứng dàn trang các mục](images/latex-for-beginners-1.svg)

### Tạo nhãn (Label)

Bạn có thể tạo nhãn cho bất kỳ lệnh phân mục nào để có thể tham chiếu đến chúng ở các phần khác trong tài liệu. Dùng `\label{labelname}` để gắn nhãn cho mục. Sau đó nhập `\ref{labelname}` hoặc `\pageref{labelname}` để tham chiếu đến mục tương ứng (hoặc số trang của nó).

$\rightarrow$ Xuống dòng bên dưới `\subsection{Stage 1}` và nhập `\label{sec1}`. $\rightarrow$ Trong mục **Results**, nhập `Referring to section \ref{sec1} on page \pageref{sec1}`.

Tài liệu của bạn sẽ trở thành như sau:

```tex
--8<-- "docs/tools/images/latex-for-beginners-2.tex:preamble"

--8<-- "docs/tools/images/latex-for-beginners-2.tex:header"

--8<-- "docs/tools/images/latex-for-beginners-2.tex:sections"
--8<-- "docs/tools/images/latex-for-beginners-2.tex:ending"
```

$\rightarrow$ Biên dịch và kiểm tra tài liệu PDF (bạn có thể cần biên dịch liên tiếp hai lần):

![Tham chiếu chéo mục và số trang](images/latex-for-beginners-2.svg)

### Tạo mục lục (TOC)

Nếu bạn sử dụng các lệnh phân mục, bạn có thể dễ dàng tạo mục lục. Dùng `\tableofcontents` để tạo mục lục trong tài liệu. Thông thường, chúng ta đặt mục lục ngay sau tiêu đề.

Bạn cũng có thể muốn đổi số trang thành chữ số La Mã (i, ii, iii) để đảm bảo phần nội dung chính của tài liệu bắt đầu từ trang 1. Số trang có thể chuyển đổi qua lại giữa chữ số Ả Rập và chữ số La Mã bằng lệnh `\pagenumbering{...}`.

$\rightarrow$ Sau `\maketitle`, nhập nội dung sau:

```tex
--8<-- "docs/tools/images/latex-for-beginners-3.tex:toc"
```

Lệnh `\newpage` sẽ sang một trang mới để chúng ta thấy rõ tác dụng của lệnh `\pagenumbering`. Phần đầu tài liệu của bạn trông như sau:

```tex
--8<-- "docs/tools/images/latex-for-beginners-3.tex:preamble"

--8<-- "docs/tools/images/latex-for-beginners-3.tex:header"

--8<-- "docs/tools/images/latex-for-beginners-3.tex:toc"
```

$\rightarrow$ Biên dịch và kiểm tra tài liệu (có thể cần biên dịch nhiều lần, từ đây về sau sẽ không nhắc lại nữa).

Trang đầu tiên của tài liệu trông như sau:

![Trang mục lục](images/latex-for-beginners-3.svg)

Trang thứ hai:

![Trang nội dung sau mục lục](images/latex-for-beginners-4.svg)

## Xử lý văn bản

### Hỗ trợ phông chữ tiếng Trung

Với những người đọc bài viết này để học LaTeX (từ bản gốc tiếng Trung), điều đầu tiên cần nắm tự nhiên là cách hỗ trợ phông chữ tiếng Trung trong LaTeX. Thực tế có nhiều cách để LaTeX hỗ trợ tiếng Trung. Ở đây chúng tôi chỉ đưa ra giải pháp **đơn giản nhất**: sử dụng gói `CTeX`. Bạn chỉ cần thêm vào phần khai báo đầu trang (preamble) của tài liệu:

```tex
\usepackage[UTF8]{ctex}
```

là được. Khi biên dịch tài liệu, hãy dùng lệnh `xelatex` vì nó hỗ trợ phông chữ tiếng Trung.

### Hiệu ứng phông chữ

LaTeX có nhiều hiệu ứng phông chữ khác nhau, dưới đây liệt kê một phần:

```tex
--8<-- "docs/tools/images/latex-for-beginners-5.tex:example"
```

Kết quả như sau:

![Hiệu ứng phông chữ](images/latex-for-beginners-5.svg)

$\rightarrow$ Hãy thêm văn bản vào tài liệu của bạn và thử nghiệm các hiệu ứng phông chữ khác nhau.

### Chữ màu

Để tài liệu hỗ trợ chữ màu, bạn cần sử dụng gói mở rộng (package). Bạn có thể nạp nhiều gói để tăng cường hiệu ứng dàn trang của LaTeX. Lệnh nạp gói được đặt ở phần khai báo đầu trang (tức là trước lệnh `\begin{document}`). Dùng `\usepackage[options]{package}` để nạp gói. Trong đó **package** là tên gói, còn **options** là các tham số chỉ định đặc tính của gói.

Sau khi dùng `\usepackage{color}`, chúng ta có thể gọi các màu thông dụng:

![Chữ màu và màu nền](images/latex-for-beginners-6.svg)

Mã nguồn để dùng chữ màu là:

```tex
{\color{colorname}text}
```

Trong đó **colorname** là tên màu bạn muốn, **text** là nội dung văn bản có màu. Lưu ý rằng trong ảnh ví dụ, chữ màu vàng và màu trắng có màu nền chữ; chúng ta cũng có thể dùng lệnh `\colorbox` trong gói Color để tạo hiệu ứng này. Cách dùng như sau:

```tex
\colorbox{colorname}{text}
```

$\rightarrow$ Nhập `\usepackage{color}` trước `\begin{document}`. $\rightarrow$ Nhập `{\color{red}fire}` vào nội dung tài liệu. $\rightarrow$ Biên dịch và kiểm tra nội dung tệp PDF.

Từ "fire" sẽ có màu đỏ.

Bạn cũng có thể thêm một số tham số để gọi nhiều màu hơn, thậm chí tự định nghĩa màu bạn cần. Nhưng phần này vượt quá phạm vi bài viết. Nếu muốn tìm hiểu thêm về chữ màu, hãy đọc [chương Colors](http://en.wikibooks.org/wiki/LaTeX/Colors) trên LaTeX Wikibook.

### Cỡ chữ

Tiếp theo chúng ta liệt kê một số lệnh thiết lập cỡ chữ trong LaTeX:

```tex
--8<-- "docs/tools/images/latex-for-beginners-7.tex:example"
```

Kết quả như sau:

![Cỡ chữ](images/latex-for-beginners-7.svg)

$\rightarrow$ Thử điều chỉnh cỡ chữ cho văn bản của bạn.

### Thụt đầu dòng đoạn văn

Mặc định trong LaTeX, đoạn đầu tiên của mỗi mục sẽ viết sát lề trái (không thụt đầu dòng), còn các đoạn tiếp theo sẽ thụt đầu dòng. Nếu muốn một đoạn viết sát lề trái, chỉ cần thêm lệnh `\noindent` trước đoạn đó. Nếu muốn tất cả các đoạn trên toàn cục đều sát lề trái, hãy dùng lệnh `\setlength{\parindent}{0pt}` tại một vị trí trong tài liệu, mọi đoạn văn sau đó sẽ không thụt đầu dòng.

### Danh sách

LaTeX hỗ trợ hai loại danh sách: danh sách có thứ tự (`enumerate`) và danh sách không thứ tự (`itemize`). Mỗi phần tử trong danh sách được định nghĩa bằng `\item`. Danh sách có thể chứa các danh sách con lồng nhau.

$\rightarrow$ Nhập nội dung dưới đây để tạo một danh sách có thứ tự lồng danh sách không thứ tự:

```tex
--8<-- "docs/tools/images/latex-for-beginners-8.tex:example"
```

$\rightarrow$ Biên dịch và kiểm tra tài liệu PDF.

Danh sách trông như sau:

![Danh sách không thứ tự lồng trong danh sách có thứ tự](images/latex-for-beginners-8.svg)

Bạn có thể dùng tham số trong ngoặc vuông để thay đổi ký hiệu đầu dòng của danh sách không thứ tự. Ví dụ, `\item[-]` sẽ dùng dấu gạch ngang làm ký hiệu đầu dòng; bạn thậm chí có thể dùng cả một từ, chẳng hạn `\item[One]`.

Đoạn mã sau:

```tex
--8<-- "docs/tools/images/latex-for-beginners-9.tex:example"
```

tạo ra kết quả là:

![Tùy chỉnh ký hiệu danh sách](images/latex-for-beginners-9.svg)

### Chú thích và khoảng trắng

Chúng ta dùng `%` để tạo chú thích một dòng; mọi nội dung trên dòng đó nằm sau ký tự này đều sẽ bị bỏ qua cho đến khi bắt đầu dòng tiếp theo.

Đoạn mã sau:

```tex
--8<-- "docs/tools/images/latex-for-beginners-10.tex:example"
```

tạo ra kết quả là:

![Xử lý chú thích và khoảng trắng](images/latex-for-beginners-10.svg)

Nhiều dấu cách liên tiếp trong LaTeX được coi là một dấu cách. Nhiều dòng trống liên tiếp được coi là một dòng trống. Chức năng chính của dòng trống là bắt đầu một đoạn văn mới. Thông thường, LaTeX bỏ qua các ký tự trắng dư thừa; hai dấu gạch chéo ngược (`\\`) dùng để xuống dòng.

$\rightarrow$ Thử thêm chú thích và dòng trống vào tài liệu của bạn.

Nếu muốn thêm khoảng trống vào tài liệu, bạn có thể dùng lệnh `\vspace{...}`. Lệnh này tạo ra khoảng trống theo chiều dọc với chiều cao tùy chỉnh. Ví dụ `\vspace{12pt}` sẽ tạo ra một khoảng trống có chiều cao bằng chiều cao chữ 12pt.

### Ký tự đặc biệt

Các ký tự sau thuộc nhóm ký tự đặc biệt trong LaTeX:

```text
# $ % ^ & _ { } ~ \
```

Để sử dụng các ký tự này, chúng ta cần thêm dấu gạch chéo ngược phía trước để thoát ký tự (escape):

```tex
--8<-- "docs/tools/images/latex-for-beginners-11.tex:example"
```

Lưu ý khi dùng ký tự `^` và `~`, bạn cần đặt ngay sau chúng một cặp ngoặc nhọn đóng mở `{}`, nếu không chúng sẽ bị hiểu là dấu phụ âm/dấu mũ cho chữ cái, giống như `\^ e` sẽ biến thành $\mathrm {\hat{e}}$. Đoạn mã trên tạo ra kết quả sau:

![Các ký tự đặc biệt sau khi escape](images/latex-for-beginners-11.svg)

Lưu ý rằng dấu gạch chéo ngược không thể escape bằng chính dấu gạch chéo ngược (nếu không sẽ thành xuống dòng), hãy dùng lệnh `\textbackslash` để thay thế.

$\rightarrow$ Nhập mã để tạo nội dung dưới đây trong tài liệu của bạn:

![Bài tập ký tự đặc biệt](images/latex-for-beginners-12.svg)

Hãy hỏi chuyên gia hoặc xem [mã nguồn TeX](images/latex-for-beginners-12.tex) của ví dụ này để được trợ giúp.

## Bảng biểu

Lệnh `tabular` dùng để dàn trang bảng biểu. Mặc định, bảng trong LaTeX không có đường kẻ ngang và dọc — nếu cần, bạn phải tự thiết lập thủ công. LaTeX sẽ tự động điều chỉnh độ rộng của bảng dựa theo nội dung. Đoạn mã sau tạo ra một bảng:

```tex
\begin{tabular}{...}
```

Dấu ba chấm được thay thế bằng mã định nghĩa các cột của bảng:

-   `l` biểu thị một cột căn trái;
-   `r` biểu thị một cột căn phải;
-   `c` biểu thị một cột căn giữa;
-   `|` biểu thị một đường kẻ dọc ngăn cột;

Ví dụ, `{lll}` sẽ tạo một bảng gồm ba cột căn trái và không có đường kẻ dọc hiển thị; `{|l|l|r|}` sẽ tạo bảng ba cột, hai cột đầu căn trái, cột cuối căn phải, và có đường kẻ dọc ngăn giữa các cột liền kề.

Dữ liệu của bảng được nhập sau `\begin{tabular}`:

-   `&` dùng để ngăn cách các cột;
-   `\\` dùng để xuống dòng;
-   `\hline` biểu thị chèn một đường kẻ ngang chạy suốt tất cả các cột;
-   `\cline{1-2}` sẽ chèn một đường kẻ ngang ở cột thứ nhất và cột thứ hai.

Cuối cùng dùng `\end{tabular}` để kết thúc bảng. Xét một số ví dụ:

```tex
--8<-- "docs/tools/images/latex-for-beginners-13.tex:example1"

--8<-- "docs/tools/images/latex-for-beginners-13.tex:example2"

--8<-- "docs/tools/images/latex-for-beginners-13.tex:example3"
```

Kết quả như sau:

![Căn lề và đường viền của bảng](images/latex-for-beginners-13.svg)

### Thực hành

Hãy thử vẽ bảng sau:

![Bài tập bảng biểu](images/latex-for-beginners-14.svg)

## Hình ảnh

Chương này giới thiệu cách chèn hình ảnh vào tài liệu LaTeX. Ở đây chúng ta cần nạp gói **graphicx**. Tệp ảnh nên là PDF, PNG, JPEG hoặc GIF. Đoạn mã sau sẽ chèn một bức ảnh tên là `myimage`:

```tex
\begin{figure}[h]
  \centering
  \includegraphics[width=1\textwidth]{myimage}
  \caption{Here is my image}
  \label{image-myimage}
\end{figure}
```

`[h]` là tham số vị trí, **h** nghĩa là đặt hình xấp xỉ tại đây (nếu đủ chỗ). Có các tùy chọn khác: **t** nghĩa là đặt ở đầu trang; **b** nghĩa là đặt ở cuối trang; **p** nghĩa là sang một trang riêng để đặt hình. Bạn cũng có thể thêm tham số **!** để ép đặt tại vị trí chỉ định (dù hiệu ứng dàn trang có thể không đẹp lắm).

`\centering` căn hình ảnh vào chính giữa trang. Nếu không có lệnh này, mặc định sẽ căn trái. Dùng lệnh này rất hợp lý vì chú thích (caption) của hình cũng được căn giữa.

Lệnh `\includegraphics{...}` tự động đưa hình vào tài liệu của bạn; tệp ảnh nên được đặt cùng thư mục với tệp TeX.

`[width=1\textwidth]` là một tham số tùy chọn chỉ định chiều rộng của ảnh — bằng chiều rộng của văn bản. Chiều rộng cũng có thể tính bằng centimet. Bạn cũng có thể dùng `[scale=0.5]` để thu phóng ảnh theo tỷ lệ (ví dụ là thu nhỏ một nửa).

`\caption{...}` định nghĩa tiêu đề (chú thích) của hình. Nếu sử dụng lệnh này, LaTeX sẽ tự động đánh số thứ tự bắt đầu bằng "Figure" cho hình của bạn. Bạn có thể dùng `\listoffigures` để tạo danh mục hình ảnh.

`\label{...}` tạo một nhãn để bạn có thể tham chiếu.

### Thực hành

$\rightarrow$ Thêm `\usepackage{graphicx}` vào phần khai báo đầu trang của tài liệu. $\rightarrow$ Tìm một bức ảnh và đặt vào thư mục **LaTeX course** của bạn. $\rightarrow$ Tại nơi bạn muốn thêm ảnh, nhập nội dung sau:

```tex
\begin{figure}[h!]
  \centering
  \includegraphics[width=1\textwidth]{ImageFilename}
  \caption{My test image}
\end{figure}
```

Thay **ImageFilename** bằng tên tệp của bạn (không bao gồm phần mở rộng). Nếu tên tệp có dấu cách, hãy bọc trong dấu ngoặc kép, ví dụ `"screen 20"`.

$\rightarrow$ Biên dịch và kiểm tra tệp.

## Công thức

Một trong những lý do chính để sử dụng LaTeX là khả năng dàn trang công thức một cách dễ dàng. Chúng ta sử dụng chế độ toán học (math mode) để dàn trang công thức.

### Chèn công thức

Bạn có thể dùng một cặp `$` để bật chế độ toán học, dùng để viết công thức cùng dòng (inline). Ví dụ `$1+2=3$` cho kết quả là $1+2=3$.

Nếu bạn muốn công thức hiển thị thành một khối riêng (display math), có thể dùng `$$...$$` (hiện nay chúng tôi khuyến khích dùng `\[...\]`, vì cách trước có thể gây ra khoảng cách không đẹp). Ví dụ, `$$1+2=3$$` cho kết quả là

$$
1+2=3
$$

Nếu muốn tạo công thức có đánh số, có thể dùng `\begin{equation}...\end{equation}`. Ví dụ:

```tex
\begin{equation}
  1+2=3
\end{equation}
```

Kết quả tạo ra là:

![equation](images/latex-equation.svg)

Số 6 đại diện cho số thứ tự của chương, chỉ xuất hiện khi tài liệu của bạn có thiết lập chương, chẳng hạn loại tài liệu **report**.

Dùng `\begin{eqnarray}...\end{eqnarray}` để viết một nhóm công thức có đánh số. Ví dụ:

```tex
\begin{eqnarray}
  a & = & b + c \\
  & = & y - z
\end{eqnarray}
```

Kết quả tạo ra là:

![eqnarray](images/latex-eqnarray.svg)

Để viết công thức không đánh số, chỉ cần thêm ký tự `*` vào sau tên môi trường, chẳng hạn `{equation*}`, `{eqnarray*}`.

??? warning "Warning"
    Có thể thấy khi dùng `eqnarray`, sẽ gặp vấn đề như khoảng trống xung quanh dấu bằng quá lớn.
    
    Có thể dùng môi trường `align` trong gói `amsmath`:
    
    ```tex
    \usepackage{amsmath}
    ...
    \begin{align}
      a & = b + c \\
        & = y - z
    \end{align}
    ```
    
    Hoặc dùng môi trường `aligned` bên trong công thức khối riêng. Thêm dấu sao vào sau tên của chúng thì công thức sẽ không có số thứ tự.
    
    Xem chi tiết tại mục "4.4 多行公式" (Công thức nhiều dòng) trong tài liệu đầu tiên của phần [Đọc thêm](#đọc-thêm).

### Ký hiệu toán học

Mặc dù một số ký hiệu cơ bản có thể gõ trực tiếp, nhưng phần lớn các ký hiệu đặc biệt cần dùng lệnh để hiển thị.

Bài viết này chỉ là hướng dẫn nhập môn về ký hiệu toán học; chương ký hiệu toán học của LaTeX Wikibook là một hướng dẫn khác hay và đầy đủ hơn. Nếu muốn tìm hiểu thêm về ký hiệu toán học, vui lòng tham khảo tại đó. Nếu bạn muốn tìm một ký hiệu cụ thể, có thể dùng [Detexify](http://detexify.kirelabs.org), công cụ này có thể nhận diện ký tự viết tay.

#### Chỉ số trên và chỉ số dưới

Chỉ số trên (Powers) dùng `^` để biểu thị, ví dụ `$n^2$` cho kết quả là $n^2$.

Chỉ số dưới (Indices) dùng `_` để biểu thị, ví dụ `$2_a$` cho kết quả là $2_a$.

Nếu nội dung của chỉ số trên hoặc chỉ số dưới chứa nhiều ký tự, hãy bọc chúng bằng cặp dấu ngoặc nhọn. Ví dụ `$b_{a-2}$` cho kết quả là $b_{a-2}$.

#### Phân số

Phân số được chèn bằng lệnh `\frac{numerator}{denominator}`. Ví dụ `$$\frac{a}{3}$$` cho kết quả là

$$
\frac{a}{3}
$$

Phân số có thể lồng nhau. Ví dụ `$$\frac{y}{\frac{3}{x}+b}$$` cho kết quả là

$$
\frac{y}{\frac{3}{x}+b}
$$

#### Dấu căn

Chúng ta dùng lệnh `\sqrt{...}` để chèn dấu căn. Nội dung trong dấu ba chấm được thay bằng biểu thức dưới dấu căn. Nếu cần thêm bậc của căn, chỉ cần bọc trong cặp dấu ngoặc vuông.

Ví dụ `$$\sqrt{y^2}$$` cho kết quả là

$$
\sqrt{y^2}
$$

Còn `$$\sqrt[x]{y^2}$$` cho kết quả là

$$
\sqrt[x]{y^2}
$$

#### Tổng và tích phân

Dùng `\sum` và `\int` để chèn ký hiệu tổng và tích phân. Đối với cả hai ký hiệu, cận trên dùng `^` để biểu thị, còn cận dưới dùng `_` để biểu thị.

`$$\sum_{x=1}^5 y^z$$` cho kết quả là

$$
\sum_{x=1}^5y^z
$$

Còn `$$\int_a^b f(x)$$` cho kết quả là

$$
\int_a^b f(x)
$$

#### Chữ cái Hy Lạp

Chúng ta có thể biểu thị chữ cái Hy Lạp bằng dấu gạch chéo ngược kèm tên chữ cái Hy Lạp. Chữ cái đầu viết hoa hay viết thường quyết định dạng viết hoa hay thường của chữ cái Hy Lạp. Ví dụ:

-   `$\alpha$`=$\alpha$
-   `$\beta$`=$\beta$
-   `$\delta, \Delta$`=$\delta, \Delta$
-   `$\pi, \Pi$`=$\pi, \Pi$
-   `$\sigma, \Sigma$`=$\sigma, \Sigma$
-   `$\phi, \Phi, \varphi$`=$\phi, \Phi, \varphi$
-   `$\psi, \Psi$`=$\psi, \Psi$
-   `$\omega, \Omega$`=$\omega, \Omega$

### Thực hành

$\rightarrow$ Viết mã để tạo các công thức sau:

![Bài tập công thức](images/latex-for-beginners-15.svg)

Nếu cần trợ giúp, có thể xem [mã nguồn TeX](images/latex-for-beginners-15.tex) của ví dụ này.

## Tài liệu tham khảo

### Giới thiệu

LaTeX có thể dễ dàng chèn tài liệu tham khảo cũng như mục lục. Phần này sẽ giới thiệu cách sử dụng một tệp BibTeX riêng để lưu trữ tài liệu tham khảo.

### Định dạng tệp BibTeX

Tệp BibTeX chứa toàn bộ tài liệu mà bạn muốn trích dẫn trong văn bản của mình. Phần mở rộng của tệp này là `.bib`. Tên tệp nên đặt trùng với tên tài liệu TeX của bạn. Tệp `.bib` là tệp văn bản thuần túy. Bạn cần nhập tài liệu tham khảo theo định dạng sau:

```text
@article{
    Birdetal2001,
    Author = {Bird, R. B. and Smith, E. A. and Bird, D. W.},
    Title = {The hunting handicap: costly signaling in human foraging strategies},
    Journal = {Behavioral Ecology and Sociobiology},
    Volume = {50},
    Pages = {9-19},
    Year = {2001} 
}
```

Mỗi tài liệu tham khảo trước tiên khai báo loại tài liệu (reference type) của nó. Ví dụ trên sử dụng `@article`; các loại khác bao gồm `@book`, `@incollection` dùng để trích dẫn một chương trong sách, `@inproceedings` dùng để trích dẫn bài báo hội nghị. Bạn có thể xem thêm các loại được hỗ trợ [tại đây](http://en.wikibooks.org/wiki/LaTeX/Bibliography_Management).

Trong cặp ngoặc nhọn tiếp theo, trước hết phải liệt kê một khóa trích dẫn (citation key). Phải đảm bảo khóa trích dẫn của các tài liệu bạn trích dẫn là khác nhau. Bạn có thể tự đặt chuỗi khóa tùy ý, nhưng dùng tên tác giả đầu tiên kèm năm xuất bản sẽ là một lựa chọn rõ nghĩa.

Các dòng tiếp theo gồm các thông tin của tài liệu theo định dạng sau:

```text
Field name = {field contents},
```

Bạn có thể dùng lệnh LaTeX để tạo hiệu ứng chữ đặc biệt. Chẳng hạn chữ in nghiêng có thể dùng `\emph{Rattus norvegicus}`.

Đối với những chữ cái cần giữ viết hoa, hãy bọc chúng trong ngoặc nhọn. BibTeX sẽ tự động chuyển tất cả các chữ cái viết hoa trong tiêu đề (ngoại trừ chữ cái đầu tiên) thành chữ thường. Ví dụ `Dispersal in the contemporary United States` sẽ cho kết quả $\text{Dispersal in the contemporary united states}$, trong khi `Dispersal in the contemporary {U}nited {S}tates` sẽ cho kết quả $\text{Dispersal in the contemporary United States}$.

Bạn có thể viết tay tệp BibTeX hoặc sử dụng phần mềm để tạo.

### Chèn danh sách tài liệu tham khảo

Dùng các lệnh sau để chèn danh sách tài liệu tham khảo tại vị trí hiện tại trong tài liệu:

```tex
\bibliographystyle{plain}
\bibliography{references}
```

Tài liệu tham khảo được viết trong `references.bib`.

### Trích dẫn tài liệu tham khảo

Dùng `\cite{citationkey}` để chèn chú thích trích dẫn tại nơi bạn muốn tham chiếu tài liệu. Nếu bạn không muốn chèn ký hiệu trích dẫn trong phần nội dung chính nhưng vẫn muốn tài liệu đó hiển thị trong danh sách tài liệu tham khảo, hãy dùng lệnh `\nocite{citationkey}`.

Để chèn thông tin số trang vào trích dẫn, hãy dùng ngoặc vuông: `\cite[p. 215]{citationkey}`.

Để trích dẫn nhiều tài liệu cùng lúc, dùng dấu phẩy ngăn cách: `\cite{citation01,citation02,citation03}`.

### Định dạng trích dẫn

#### Trích dẫn đánh số

LaTeX bao gồm nhiều định dạng trích dẫn đánh số trong dòng:

**Plain** Dạng số được bọc trong ngoặc vuông, như $[1]$. Danh sách tài liệu được sắp xếp theo thứ tự bảng chữ cái của tác giả đầu tiên. Tên của mỗi tác giả được viết đầy đủ.

**Abbrv** Giống với **plain**, nhưng tên tác giả được viết tắt.

**Unsrt** Giống với **plain**, nhưng thứ tự danh sách tài liệu được sắp xếp theo trình tự xuất hiện khi trích dẫn trong bài.

**Alpha** Giống với **plain**, nhưng nhãn trích dẫn là sự kết hợp giữa tên tác giả và năm xuất bản chứ không phải số, ví dụ $[Kop10]$.

#### Trích dẫn theo tác giả và năm

Nếu muốn sử dụng trích dẫn theo tác giả và năm, hãy dùng gói **natbib**. Nó dùng lệnh `\citep{...}` để tạo một trích dẫn trong ngoặc vuông như $[Koppe,2010]$, và dùng lệnh `\citet{...}` để tạo một trích dẫn chỉ đặt năm trong ngoặc vuông như $Koppe [2010]$. Xem thêm cách dùng [tại đây](http://mirror.ctan.org/macros/latex/contrib/natbib/natnotes.pdf).

Gói Natbib cũng có ba kiểu định dạng: **plainnat**, **abbrvnat** và **unsrtnat**, chúng có tác dụng tương tự như **plain**, **abbrv** và **unsrt**.

#### Các định dạng trích dẫn khác

Nếu cần sử dụng định dạng khác, hãy tạo một tệp định dạng (tệp `.bst`) trong cùng thư mục; khi sử dụng định dạng đó, hãy gọi lệnh `\bibliographystyle{...}` với tên tệp tương ứng.

### Thực hành

$\rightarrow$ Tạo một tệp BibTeX mới cùng tên trong cùng thư mục và nhập thông tin tài liệu tham khảo đúng định dạng. $\rightarrow$ Chuyển sang tài liệu TeX, dùng các lệnh `\cite`, `\bibliographystyle` và `\bibliography` để trích dẫn tài liệu. $\rightarrow$ Biên dịch tệp TeX. $\rightarrow$ Chuyển sang tệp BibTeX và biên dịch (nhấn nút **Typeset**) $\rightarrow$ Chuyển lại tệp TeX và biên dịch **hai lần**, sau đó kiểm tra tài liệu PDF.

## Đọc thêm

-   Giới thiệu (không quá) ngắn gọn về LATEX 2ε <https://github.com/CTeX-org/lshort-zh-cn/releases/download/v6.02/lshort-zh-cn.pdf> hoặc Tìm hiểu LaTeX 2ε trong 112 phút.

-   LaTeX Project <http://www.latex-project.org/> Official website - has links to documentation, information about installing LATEX on your own computer, and information about where to look for help.

-   LaTeX Wikibook <http://en.wikibooks.org/wiki/LaTeX/> Comprehensive and clearly written, although still a work in progress. A downloadable PDF is also available.

-   Comparison of TeX Editors on Wikipedia <http://en.wikipedia.org/wiki/Comparison_of_TeX_editors> Information to help you to choose which L A TEX editor to install on your own computer.

-   TeX Live <http://www.tug.org/texlive/>"An easy way to get up and running with the TeX document production system". Available for Unix and Windows (links to MacTeX for MacOSX users). Includes the TeXworks editor.

-   Workbook Source Files <http://edin.ac/17EQPM1> Download the .tex file and other files needed to compile this workbook.

**Bài viết này được dịch từ [http://www.docs.is.ed.ac.uk/skills/documents/3722/3722-2014.pdf](https://web.archive.org/web/20220309055041/http://www.docs.is.ed.ac.uk/skills/documents/3722/3722-2014.pdf)**, có chỉnh sửa nhẹ dựa trên các tài liệu khác.
