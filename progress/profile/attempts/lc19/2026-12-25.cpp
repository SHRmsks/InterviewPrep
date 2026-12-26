// ── Paste 1 at 11:21 ──
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode* dummy = new ListNode(1e9);
        dummy-> next = head;
        ListNode* tmp = dummy;
        vector<ListNode*> arr;
      
        
        while (tmp){
            arr.push_back(tmp);
            tmp = tmp-> next; 
        }
        ListNode* prev = arr[arr.size()-1-n]; 
        ListNode* curr = arr[arr.size()-n];
        prev-> next = curr-> next; 
        curr -> next=nullptr;
        return dummy -> next;
        }
};
