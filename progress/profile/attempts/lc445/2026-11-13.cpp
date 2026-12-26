// ── Paste 1 at 10:00 ──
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
        int c =0; 
        while (l1){
            s1.push_back(l1-> val); 
           l1= l1-> next; 
        }
        while (l2){
           s2.push_back(l2-> val); 
           l2= l2-> next; 
        }
        ListNode* curr =nullptr; 
        while (!s1.empty() && !s2.empty()){
                int v = s1.back() + s2.back()+ c;
                c = v/10; 
                ListNode* tmp=  new ListNode(v%10); 
                tmp -> next = curr; 
                curr = tmp; 
                s1.pop_back(); s2.pop_back();
        }
        while(!s1.empty()){
            int v = s1.back()+ c; 
            c= v/10; 
            ListNode* tmp=  new ListNode(v%10); 
            tmp -> next = curr; 
            curr = tmp; 
            s1.pop_back();
        }
      while(!s2.empty()){
            int v = s2.back()+ c; 
            c= v/10; 
            ListNode* tmp=  new ListNode(v%10); 
            tmp -> next = curr; 
            curr = tmp; 
            s2.pop_back();
        }
        return curr; 
    }
};

// ── Paste 2 at 10:01 ──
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
        int c =0; 
        while (l1){
            s1.push_back(l1-> val); 
           l1= l1-> next; 
        }
        while (l2){
           s2.push_back(l2-> val); 
           l2= l2-> next; 
        }
        ListNode* curr =nullptr; 
        while (!s1.empty() && !s2.empty()){
                int v = s1.back() + s2.back()+ c;
                c = v/10; 
                ListNode* tmp=  new ListNode(v%10); 
                tmp -> next = curr; 
                curr = tmp; 
                s1.pop_back(); s2.pop_back();
        }
        while(!s1.empty()){
            int v = s1.back()+ c; 
            c= v/10; 
            ListNode* tmp=  new ListNode(v%10); 
            tmp -> next = curr; 
            curr = tmp; 
            s1.pop_back();
        }
      while(!s2.empty()){
            int v = s2.back()+ c; 
            c= v/10; 
            ListNode* tmp=  new ListNode(v%10); 
            tmp -> next = curr; 
            curr = tmp; 
            s2.pop_back();
        }
        if (c!=0) {
            ListNode* tmp=  new ListNode(c);
             tmp -> next = curr; 
            curr = tmp;
        } 
        return curr; 
    }
};
