#include "APC.h"
int validate_args(char *argv[])
{
    int i, start;
    for(int k = 1; k <= 3; k += 2){
        i = 0;
        start = 0;
        if(argv[k][0] == '+' || argv[k][0] == '-')
            start = 1;

        if(argv[k][start] == '\0'){
            printf("Error: Invalid operand\n");
            return FAILURE;
        }
        for(i = start; argv[k][i]; i++){
            if(!(argv[k][i] >= '0' && argv[k][i] <= '9'))
            {
                printf("Error: Operand must contain only digits\n");
                return FAILURE;
            }
        }
        if(argv[k][start] == '0' && argv[k][start + 1] != '\0')
        {
            printf("Error: Operand should not start with zero\n");
            return FAILURE;
        }
    }
    if((argv[2][0] != '+' && argv[2][0] != '-' && argv[2][0] != '*' && argv[2][0] != '/') ||argv[2][1] != '\0'){
        printf("Error: Invalid operator\n");
        return FAILURE;
    }

    return SUCCESS;
}
void create_list(Dlist **head1,Dlist **head2,Dlist **tail1,Dlist **tail2,char *oper1,char *oper2){
    char * large,* small;
    int len1=strlen(oper1);
    int len2=strlen(oper2);
    if(len1>len2){
        large=oper1;
        small=oper2; 
    }
    else if(len1<len2){
        large=oper2;
        small=oper1;
    }
    else{
        if(strcmp(oper1,oper2)>0){
            large=oper1;
            small=oper2;
        }
        else{
            large=oper2;
            small=oper1;
        }
    }
    
    int i=0;
    while(large[i]){
        Dlist *new=malloc(sizeof(Dlist));
        new->data=large[i]-'0';
        new->prev=NULL;
        new->next=NULL;
        if(*head1==NULL && *tail1==NULL){
            *head1=new;
            *tail1=new;
        }
        else {
            new->prev=*tail1;
            (*tail1)->next=new;
            *tail1=new;
        }
    
        i++;
    }
    i=0;
    while(small[i]){
        Dlist *new=malloc(sizeof(Dlist));
        new->data=small[i]-'0';
        new->prev=NULL;
        new->next=NULL;
        if(*head2==NULL && *tail2==NULL){
            *head2=new;
            *tail2=new;
        }
        else{
            new->prev=*tail2;
            (*tail2)->next=new;
            *tail2=new;
        }
        i++;
    }
}
void create_div_list(Dlist **head1,Dlist **head2,Dlist **tail1,Dlist **tail2,char *oper1,char *oper2){
    
    int i=0;
    while(oper1[i]){
        Dlist *new=malloc(sizeof(Dlist));
        new->data=oper1[i]-'0';
        new->prev=NULL;
        new->next=NULL;
        if(*head1==NULL && *tail1==NULL){
            *head1=new;
            *tail1=new;
        }
        else {
            new->prev=*tail1;
            (*tail1)->next=new;
            *tail1=new;
        }
    
        i++;
    }
    i=0;
    while(oper2[i]){
        Dlist *new=malloc(sizeof(Dlist));
        new->data=oper2[i]-'0';
        new->prev=NULL;
        new->next=NULL;
        if(*head2==NULL && *tail2==NULL){
            *head2=new;
            *tail2=new;
        }
        else{
            new->prev=*tail2;
            (*tail2)->next=new;
            *tail2=new;
        }
        i++;
    }
}
void print_list(Dlist *head){
    if(head==NULL){
        printf("List1 is Empty\n");
    }
    while(head!=NULL){
        printf("%d ",head->data);
        head=head->next;
    }
    printf("\n");
}
void print_result(Dlist *head,char sign)
{
    if(head == NULL){
        printf("Result: 0\n");
        return;
    }
    if(head->data == 0 && head->next == NULL)
        sign = '+';
    printf("Result: ");
    if(sign == '-')
        printf("-");
    while(head != NULL){
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}

void add(Dlist *head1,Dlist *head2,Dlist *tail1,Dlist *tail2,char sign){
    Dlist *head3=NULL;
    Dlist *tail3=NULL;
    int carry=0,sum=0;
    while(tail1!=NULL || tail2!=NULL || carry!=0){
        int digit1=0,digit2=0;
        if(tail1!=NULL){
            digit1=tail1->data;
            tail1=tail1->prev;
        }
        if(tail2!=NULL){
            digit2=tail2->data;
            tail2=tail2->prev;
        }
        sum=digit1+digit2+carry;
        carry=sum/10;
        Dlist *new=malloc(sizeof(Dlist));
        new->prev=NULL;
        new->data=sum%10;
        if(head3==NULL && tail3==NULL){
            head3=new;
            tail3=new;
            new->next=NULL;
        }
        else{
            new->next=head3;
            head3->prev=new;
            head3=new;
        }

    }
    print_result(head3,sign);
}


Dlist *sub(Dlist *head1,Dlist *head2,Dlist *tail1,Dlist *tail2,char sign,char *argv[]){
    Dlist *head3=NULL;
    Dlist *tail3=NULL;
    int subtrc=0,borrow=0;
    while(tail1!=NULL || tail2!=NULL){
        int digit1=0,digit2=0;
        if(tail1!=NULL){
            if(borrow==1){
                digit1=(tail1->data)-1;
                borrow=0;
            }
            else{
                digit1=tail1->data;
            }
            tail1=tail1->prev;
        }
        if(tail2!=NULL){
            digit2=tail2->data;
            tail2=tail2->prev;
        }
        if(digit1<digit2){
            subtrc=(digit1+10)-digit2;
            borrow=1;
        }
        else{
            subtrc=digit1-digit2;
        }
        Dlist *new=malloc(sizeof(Dlist));
        new->prev=NULL;
        new->data=subtrc;
        if(head3==NULL && tail3==NULL){
            head3=new;
            tail3=new;
            new->next=NULL;
        }
        else{
            new->next=head3;
            head3->prev=new;
            head3=new;
        }

    }
    while(head3->data == 0 && head3->next != NULL){
    Dlist *temp = head3;
    head3 = head3->next;
    head3->prev = NULL;
    free(temp);
    }
    if(argv[2][0]!='/'){
        print_result(head3,sign);
    }
    else{
        return head3;
    }
}

void mul(Dlist *head1,Dlist *head2,Dlist *tail1,Dlist *tail2,char sign){
    Dlist *head3=NULL;
    Dlist *tail3=NULL;
    Dlist *temp=head1;
    int len1=0,len2=0;
    while(temp){
        len1++;
        temp=temp->next;
    }
    temp=head2;
    while(temp){
        len2++;
        temp=temp->next;
    }
    for(int i=1;i<=(len1+len2);i++){
        Dlist *new=malloc(sizeof(Dlist));
        new->data=0;
        new->prev=NULL;
        new->next=NULL;
        if(head3==NULL && tail3==NULL){
            head3=new;
            tail3=new;
        }
        else{
            new->next=head3;
            head3->prev=new;
            head3=new;
        }
    }
    int sum=0,carry,shift=0;
    Dlist *res;
    while(tail2!=NULL){
        res=tail3;
        carry=0;
        for(int i=0;i<shift;i++){
                res=res->prev;
        }
        temp=tail1;
        while(temp!=NULL || carry!=0){
            sum=carry;
            if(temp!=NULL){
                sum+=(temp->data * tail2->data);
                temp=temp->prev;
            }
            sum+=res->data;
            res->data=sum%10;
            carry=sum/10;
           res=res->prev;
               
        }
        shift++;
        tail2=tail2->prev;
    }
    while(head3!=NULL && head3->data==0 && head3->next!=NULL){
        Dlist *del = head3;
        head3 = head3->next;
        head3->prev = NULL;
        free(del);
    }

    print_result(head3,sign);
}
void division(Dlist *head1,Dlist *head2,Dlist *tail1,Dlist *tail2,char sign,char *argv[]){
  int count=0;
   if(head2->data == 0 && head2->next == NULL){
        printf("Error: Division by zero\n");
        return;
    }
    Dlist *remainder = copy_list(head1);
    Dlist *rem_tail = remainder;
    while(rem_tail->next != NULL){
        rem_tail = rem_tail->next;
    }
    while(compare_lists(remainder, head2) >= 0){
        Dlist *result = sub(remainder,head2,rem_tail, tail2,'+',argv);
        free_list(remainder);
        remainder = result;
        rem_tail = remainder;
         while(rem_tail->next != NULL){
            rem_tail = rem_tail->next;
        }
        count++;
    }
    printf("Quotient = ");
    if(sign == '-' && count != 0)
        printf("-");
    printf("%d\n", count);
    printf("Remainder = ");
   while(remainder != NULL){
    printf("%d", remainder->data);
    remainder = remainder->next;
    }
    printf("\n");
    free_list(remainder);
}
Dlist *copy_list(Dlist *head){
    Dlist *new_head = NULL;
    Dlist *tail = NULL;
    while(head){
        Dlist *new = malloc(sizeof(Dlist));
        new->data = head->data;
        new->prev = tail;
        new->next = NULL;
        if(new_head == NULL)
            new_head = new;
        else
            tail->next = new;
        tail = new;
        head = head->next;
    }
    return new_head;
}
int compare_lists(Dlist *head1, Dlist *head2)
{
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;
    int len1 = 0, len2 = 0;
    while(temp1){
        len1++;
        temp1 = temp1->next;
    }
    while(temp2){
        len2++;
        temp2 = temp2->next;
    }
    if(len1 > len2)
        return 1;
    if(len1 < len2)
        return -1;
    while(head1 && head2){
        if(head1->data > head2->data)
            return 1;
        if(head1->data < head2->data)
            return -1;
        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}
void free_list(Dlist *head){
    Dlist *temp;
     while(head != NULL){
        temp = head;
        head = head->next;
        free(temp);
    }
}
