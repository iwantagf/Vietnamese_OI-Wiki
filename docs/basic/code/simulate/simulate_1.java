import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int u = input.nextInt();
        int d = input.nextInt();
        int n = input.nextInt();
        int time = 0, dist = 0;
        while (true) {  // Dùng vòng lặp vô hạn để duyệt
            dist += u;
            time++;
            if (dist >= n) {
                break;  // Thỏa mãn điều kiện thì thoát khỏi vòng lặp vô hạn
            }
            dist -= d;
        }
        System.out.println(time);   // Xuất kết quả thu được
        input.close();
    }
}
