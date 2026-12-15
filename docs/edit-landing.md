disqus:

## Lưu ý trước khi chỉnh sửa

Trước hết, cảm ơn bạn đã sẵn lòng đóng góp nội dung cho **OI Wiki**.

Trước khi bắt đầu, vui lòng tìm hiểu kỹ nội dung trong [Cách thức tham gia](./intro/htc.md) và [Sổ tay định dạng](./intro/format.md) để tránh những rắc rối không đáng có khi chỉnh sửa.

Sau khi đọc xong, hãy nhấp vào nút bên dưới để bắt đầu chỉnh sửa.

???+ note "Xin lưu ý"
    -   Hãy nhớ thêm GitHub ID của bạn theo đúng định dạng vào sau trường author ở phần đầu tệp;
    -   Theo Issue [#3061](https://github.com/OI-wiki/OI-wiki/issues/3061), hiện nay các thay đổi của bạn sẽ được hợp nhất theo một trong hai cách là Rebase hoặc Squash tùy thuộc vào chất lượng Commit Message, và ở chế độ Squash bạn có thể là author thay vì committer của commit đó, xin vui lòng lưu ý.

<a id="btn-startedit" style="padding: 0.75em 1.25em; display: inline-block; line-height: 1; text-decoration: none; white-space: nowrap; cursor: pointer; border: 1px solid #6190e8; border-radius: 5px; background-color: #6190e8; color: #fff; outline: none; font-size: 0.75em;">Bắt đầu chỉnh sửa</a>

<script>
    function getQueryVariable(name, dft)
    {
        var reg = new RegExp('(^|&)' + name + '=([^&]*)(&|$)', 'i');
        var r = window.location.search.substr(1).match(reg);
        if (r != null)
        {
            return unescape(r[2]);
        }
        return dft;
    }
    document.getElementById("btn-startedit").href = "https://github.com/iwantagf/Vietnamese_OI-Wiki/edit/main/docs" + getQueryVariable("ref", "");
</script>
