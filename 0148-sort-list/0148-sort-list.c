/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

// Helper function to split the list after 'step' nodes and return the head of the rest
struct ListNode* split(struct ListNode* head, int step) {
    if (!head) return NULL;
    
    for (int i = 1; head->next && i < step; i++) {
        head = head->next;
    }
    
    struct ListNode* rest = head->next;
    head->next = NULL; // Sever the link
    return rest;
}

// Helper function to merge two sorted lists and attach them to 'prev'
// Returns the tail of the newly merged sublist
struct ListNode* merge(struct ListNode* l1, struct ListNode* l2, struct ListNode* prev) {
    struct ListNode* curr = prev;
    
    while (l1 && l2) {
        if (l1->val <= l2->val) {
            curr->next = l1;
            l1 = l1->next;
        } else {
            curr->next = l2;
            l2 = l2->next;
        }
        curr = curr->next;
    }
    
    curr->next = l1 ? l1 : l2;
    
    // Advance curr to the very end of the merged list so it acts as the new 'prev'
    while (curr->next) {
        curr = curr->next;
    }
    
    return curr;
}

struct ListNode* sortList(struct ListNode* head) {
    if (!head || !head->next) {
        return head;
    }
    
    // 1. Calculate the total length of the linked list
    int length = 0;
    struct ListNode* curr = head;
    while (curr) {
        length++;
        curr = curr->next;
    }
    
    // 2. Initialize a stack-allocated dummy node (zero heap allocation overhead)
    struct ListNode dummy;
    dummy.val = 0;
    dummy.next = head;
    
    // 3. Iteratively merge sublists of size 1, 2, 4, 8, ...
    for (int step = 1; step < length; step <<= 1) {
        struct ListNode* prev = &dummy;
        curr = dummy.next;
        
        while (curr) {
            struct ListNode* left = curr;
            struct ListNode* right = split(left, step);
            curr = split(right, step); // Remainder of the list for the next pair
            
            prev = merge(left, right, prev);
        }
    }
    
    return dummy.next;
}
