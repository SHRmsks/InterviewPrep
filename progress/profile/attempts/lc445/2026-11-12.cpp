// ── Paste 1 at 21:25 ──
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
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        int v1 =0, v2 =0;
        while (l1){
           v1=  v1*10+ l1-> val; 
           l1= l1-> next; 
        }
        while (l2){
           v2=  v2*10+ l2-> val; 
           l2= l2-> next; 
        }
        int ans = v1+v2; 

        ListNode* curr = new ListNode(0); 
        ListNode* last = curr; ListNode* lastPrev =nullptr; 
        while (ans> 0){
             ListNode* c = new ListNode(ans%10); 
             if(curr == last)  lastPrev = c; 
             c-> next =curr; 
             curr = c; 
             ans/=10; 
        }
        if (!lastPrev) return new ListNode(0); 
        lastPrev -> next =nullptr; 
        return curr; 

    }
};
