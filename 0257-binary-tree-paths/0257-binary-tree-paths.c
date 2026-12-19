/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
void dfs(struct TreeNode* node, char* path, int pathLen, char** result, int* returnSize) {
    if (!node) return;

    // Write current node value into buffer and advance the offset
    pathLen += sprintf(path + pathLen, "%d", node->val);

    // Leaf node reached: allocate exact memory and copy the path
    if (!node->left && !node->right) {
        result[*returnSize] = (char*)malloc((pathLen + 1) * sizeof(char));
        memcpy(result[*returnSize], path, pathLen + 1);
        (*returnSize)++;
        return;
    }

    // Add separator and traverse children
    path[pathLen++] = '-';
    path[pathLen++] = '>';

    dfs(node->left, path, pathLen, result, returnSize);
    dfs(node->right, path, pathLen, result, returnSize);
}

char** binaryTreePaths(struct TreeNode* root, int* returnSize) {
    *returnSize = 0;
    if (!root) return NULL;

    // Max 100 nodes per problem constraints -> max 50 leaf paths possible
    char** result = (char**)malloc(100 * sizeof(char*));
    
    // Stack-allocated buffer eliminates intermediate heap allocations
    char pathBuffer[1024];

    dfs(root, pathBuffer, 0, result, returnSize);

    return result;
}
