author: cutekibry, woruo27, Backl1ght, c-forrest

**Lý thuyết trò chơi** (game theory) là một nhánh của kinh tế học, chủ yếu nghiên cứu các hành vi phát sinh của những cá thể có tính cạnh tranh hoặc đối kháng dưới các quy tắc nhất định. Lý thuyết trò chơi quan tâm đến hành vi kỳ vọng và hành vi thực tế của các cá thể trong trò chơi, đồng thời nghiên cứu chiến lược tối ưu của họ.

Nói một cách dễ hiểu, lý thuyết trò chơi chủ yếu nghiên cứu cách nhiều người chơi lựa chọn chiến lược trong một trò chơi.

## Các khái niệm cơ bản

Phần này sẽ giới thiệu ngắn gọn một số khái niệm phổ biến trong lý thuyết trò chơi.

### Trò chơi hợp tác / không hợp tác

**Trò chơi hợp tác** (cooperative game) là trò chơi mà các bên tham gia có thể kết thành liên minh và hợp tác với nhau. Trong loại trò chơi này, hành vi không hợp tác của cá nhân thường sẽ phải chịu hình phạt từ một cơ chế bên ngoài nào đó. Ngược lại, trong **trò chơi không hợp tác** (noncooperative game) không tồn tại cơ chế như vậy; do đó, các bên tham gia hoặc là không thể kết thành liên minh, hoặc chỉ có thể dựa vào các cơ chế đe dọa đáng tin cậy để duy trì sự hợp tác.

So với trò chơi hợp tác, trò chơi không hợp tác được nghiên cứu một cách hệ thống và hoàn thiện hơn. Tất cả các trò chơi được thảo luận trong bài viết này đều là trò chơi không hợp tác.

### Trò chơi đối xứng / bất đối xứng

Trong **trò chơi đối xứng** (symmetric game), khi các người chơi khác nhau thực hiện cùng một hành động thì lợi ích thu được là giống nhau; nói cách khác, lợi ích chỉ phụ thuộc vào bản thân hành động chứ không phụ thuộc vào danh tính của người thực hiện hành động. Trò chơi không thỏa mãn điều kiện này được gọi là **trò chơi bất đối xứng** (asymmetric game).

### Trò chơi có tổng bằng không / tổng khác không

Trang chính: [Trò chơi có tổng bằng không](./zero-sum-game.md)

**Trò chơi có tổng bằng không** (zero-sum game) chỉ việc bất kể các bên thực hiện hành động nào, tổng lợi ích của tất cả các bên tham gia luôn bằng không. Thông thường, trò chơi có tổng bằng không được thảo luận liên quan đến hai người chơi; khi đó, lợi ích của một bên tất yếu là tổn thất của bên kia. Ngược lại, **trò chơi có tổng khác không** (non-zero-sum game) cho phép nhiều bên cùng thắng hoặc cùng thua, bao gồm **trò chơi có tổng dương** (positive-sum game) và **trò chơi có tổng âm** (negative-sum game), v.v.

### Trò chơi đồng thời / tuần tự

Trong **trò chơi đồng thời** (simultaneous game), tất cả người chơi đều đưa ra quyết định cùng một lúc mà không biết trước lựa chọn của người khác. Ví dụ, oẳn tù tì là một trò chơi đồng thời điển hình. Loại trò chơi này thường được biểu diễn bằng ma trận lợi ích và thường không đề cập đến khái niệm thời gian.

Ngược lại là **trò chơi tuần tự** (sequential game), tức là các người chơi hành động lần lượt. Lưu ý rằng người hành động sau ít nhất phải quan sát được một phần hành động của người hành động trước, nếu không thứ tự trước sau sẽ trở nên vô nghĩa. Trò chơi tuần tự thường được mô tả thông qua cây trò chơi.

### Trò chơi thông tin hoàn hảo / không hoàn hảo

**Thông tin hoàn hảo** (perfect information) nghĩa là tại bất kỳ thời điểm nào khi đưa ra quyết định, người chơi đều nắm rõ hoàn toàn diễn biến của tất cả các sự kiện xảy ra trước đó, bao gồm cả trạng thái ban đầu của trò chơi. Ví dụ, cờ tướng, cờ vây, v.v. thuộc loại trò chơi thông tin hoàn hảo; còn mạt chược, bài poker là trò chơi thông tin không hoàn hảo, vì người chơi không thể biết được bài trên tay của người khác. Thông tin hoàn hảo thường dùng để mô tả trò chơi tuần tự; do trong trò chơi đồng thời các người chơi không thể biết trước hành động mà đối phương sắp thực hiện, nên thông thường trò chơi đồng thời không được coi là trò chơi thông tin hoàn hảo.

### Trò chơi thông tin đầy đủ / không đầy đủ

**Thông tin đầy đủ** (complete information) nghĩa là tất cả người chơi đều hiểu biết hoàn toàn về bản thân cấu trúc trò chơi (bao gồm các lựa chọn quyết định của các bên và lợi ích cuối cùng), và những thông tin này là tri thức chung (common knowledge). Ngược lại là trò chơi thông tin không đầy đủ, trong đó một số yếu tố của trò chơi (như các lựa chọn quyết định của đối thủ hoặc hàm lợi ích) là không rõ đối với người chơi.

Điều đáng lưu ý là "thông tin đầy đủ" và "thông tin hoàn hảo" là hai khái niệm độc lập, không bao hàm lẫn nhau. Ví dụ, mạt chược là một trò chơi thông tin đầy đủ nhưng thông tin không hoàn hảo, vì luật chơi và phần thưởng được công khai, nhưng thông tin về các quân bài thì không minh bạch; trong khi một số trò chơi có mục tiêu ẩn nhưng mọi hành động đều công khai hoàn toàn thì thuộc loại trò chơi thông tin hoàn hảo nhưng thông tin không đầy đủ.

## Lý thuyết trò chơi tổ hợp

Trong lập trình thi đấu, loại trò chơi phổ biến nhất là **trò chơi tổ hợp** (combinatorial game). Thuật ngữ này thường dùng để chỉ những trò chơi khó giải do số lượng trạng thái quá lớn. Chính vì trò chơi tổ hợp nói chung khá phức tạp, lý thuyết trò chơi tổ hợp chủ yếu tập trung vào loại sau: trò chơi hai người thay phiên nhau hành động, thông tin hoàn hảo và không có yếu tố ngẫu nhiên. Cờ tướng, cờ vây, v.v. đều là những trò chơi tổ hợp điển hình.

### Trò chơi tổ hợp công bằng

Trang chính: [Trò chơi tổ hợp công bằng](./impartial-game.md)

**Trò chơi công bằng** (impartial game) là trò chơi tổ hợp thỏa mãn các điều kiện sau:

-   Ở bất kỳ trạng thái xác định nào, các hành động mà mọi người chơi có thể lựa chọn là hoàn toàn giống nhau, chỉ phụ thuộc vào trạng thái hiện tại, không phụ thuộc vào danh tính người chơi;
-   Cùng một trạng thái trong trò chơi không thể đạt tới nhiều lần, trò chơi kết thúc khi người chơi không thể hành động nữa, và trò chơi chắc chắn sẽ kết thúc sau hữu hạn bước mà không có kết quả hòa.

Trò chơi công bằng luôn là trò chơi đối xứng.

### Trò chơi tổ hợp không công bằng

Trang chính: [Trò chơi tổ hợp không công bằng](./partizan-game.md)

Khái niệm đối lập với trò chơi công bằng là **trò chơi không công bằng** (partizan game), tức là các hành động mà người chơi có thể thực hiện tại một trạng thái phụ thuộc vào danh tính của họ. Phần lớn các trò chơi cờ (như cờ vua, cờ tướng, cờ vây, cờ caro, v.v.) đều là trò chơi không công bằng, vì người chơi chỉ có thể điều khiển quân cờ của mình.

### Trò chơi thông thường / đảo ngược

Trong trò chơi tổ hợp, người chiến thắng thông thường là người chơi cuối cùng thực hiện hành động trước khi trò chơi kết thúc. Điều này được gọi là **trò chơi thông thường** (normal game). Ngược lại là **trò chơi đảo ngược** (misère game), tức là trước khi trò chơi kết thúc, người chơi cuối cùng thực hiện hành động lại là người thua cuộc.

Cả trò chơi tổ hợp công bằng và không công bằng đều có thể là trò chơi thông thường hoặc trò chơi đảo ngược.

## Tài liệu tham khảo

-   [Game theory - Wikipedia](https://en.wikipedia.org/wiki/Game_theory)
-   [Combinatorial game theory - Wikipedia](https://en.wikipedia.org/wiki/Combinatorial_game_theory)
-   [Impartial game - Wikipedia](https://en.wikipedia.org/wiki/Impartial_game)
-   [Misère - Wikipedia](https://en.wikipedia.org/wiki/Mis%C3%A8re)
