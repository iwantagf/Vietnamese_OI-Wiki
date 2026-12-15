#include "divide-and-conquer_2.h"

// Đếm số đường đi bắt đầu từ node, kéo dài xuống dưới và có tổng trọng số bằng
// sum.
int count(TreeNode *node, int sum) {
  if (node == nullptr) return 0;
  return (node->val == sum) + count(node->left, sum - node->val) +
         count(node->right, sum - node->val);
}

// Lần lượt đếm số đường đi xuất phát từ nút hiện tại, nằm hoàn toàn trong cây
// con trái và nằm hoàn toàn trong cây con phải.
int pathSum(TreeNode *root, int sum) {
  if (root == nullptr) return 0;
  return count(root, sum) + pathSum(root->left, sum) +
         pathSum(root->right, sum);
}