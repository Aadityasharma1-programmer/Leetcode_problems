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
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        // ListNode*a=list1;
        // ListNode*b=list2;
        // ListNode dummynode(-1);
        // ListNode*temp=&dummynode;
        // while(a!=nullptr&&b!=nullptr)
        //     {  
        //         if(a->val <= b->val){
        //             temp->next=a;
        //             a=a->next;
        //         }
        //         else {
        //             temp->next=b;
        //             b=b->next;
        //         }
         
        //         temp=temp->next;
        // }
        // if(a!=nullptr){
        //     temp->next=a;
        // temp=temp->next;
        // }
        // else {
        //     temp->next=b;
        // temp=temp->next;
        // }

        // return (dummynode.next);
        ListNode *a=list1;
        ListNode *b=list2;
        ListNode dummynode(-1);
        ListNode* temp=&dummynode;
        while(a!=nullptr&&b!=nullptr){
            if(a->val<=b->val){
                temp->next=a;
                a=a->next;
            }else{
                temp->next=b;
                b=b->next;
            }
            temp=temp->next;
        }
        if(a!=nullptr){
            temp->next=a;
            temp=temp->next;
        }
        if(b!=nullptr){
            temp->next=b;
            temp=temp->next;
        }
        return dummynode.next;
        } 
    };