// ── Paste 1 at 09:58 ──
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
        deque<int> s1, s2;
        int c=0; 
        ListNode* curr = nullptr;
        while(l1){
            s1.push_back(l1-> val); 
            l1= l1-> next;
        }
        while(l2){
            s2.push_back(l2-> val); 
            l2= l2-> next;
        }
        while (!s1.empty() && !s2.empty()){
            int total =s1.back() + s2.back()+ c; 
            c = total/10; 
            ListNode * nn = new ListNode(total%10); 
            s1 .pop_back(); s2.pop_back();
            nn-> next = curr ;
            curr =nn; 
        }
        while (!s1.empty()){
            int total =s1.back() + c; 
            c = total/10; 
            ListNode * nn = new ListNode(total%10); 
            s1 .pop_back(); 
            nn-> next = curr ;
            curr =nn; 
        }
        while (!s2.empty()){
            int total =s2.back() + c; 
            c = total/10; 
            ListNode * nn = new ListNode(total%10); 
            s2.pop_back(); 
            nn-> next = curr ;
            curr =nn; 
        }
        if (c!= 0){
              ListNode * nn = new ListNode(c); 
              nn-> next = curr ;
            curr =nn; 
        }
        return curr; 

    }
};
