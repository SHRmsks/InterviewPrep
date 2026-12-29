// ── Paste 1 at 16:14 ──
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
    ListNode* partition(ListNode* head, int x) {
        ListNode* l = new ListNode(1e9); 
        l-> next = head;

        ListNode* a = new ListNode(1e9); 
        ListNode* aptr = a;

        ListNode* tmp = head; 
        ListNode* prev = l;
        while (tmp){
            if(tmp-> val >= x){
                prev-> next = tmp-> next; 
                ListNode* t = tmp-> next;
                tmp-> next = nullptr; 
                aptr -> next = tmp;
                aptr = tmp; 
                tmp =t; 
            }
            else{
                prev= tmp;
                tmp = tmp-> next; 
            }
        }
        prev -> next = a -> next; 
        return l-> next; 

    }
};
