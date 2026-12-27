#include "APC.h"
int compare(char *,char *);
int main(int argc,char *argv[]){
    if(argc<4){
        printf("Valid arguments missing\n");
        return 0;
    }
    if(validate_args(argv)==FAILURE){
      return 0;
    }
    char sign1='+';
    char sign2='+';
    char *num1 = argv[1];
    char *num2 = argv[3];
    if(argv[1][0]=='-' || argv[1][0]=='+'){
        sign1=argv[1][0];
        num1++;
    }
    if(argv[3][0]=='-' || argv[3][0]=='+'){
        sign2=argv[3][0];
        num2++;
    }
    if(strcmp(argv[1], "0") == 0)
        sign1 = '+';

    if(strcmp(argv[3], "0") == 0)
        sign2 = '+';
    int cmp=compare(num1,num2);

    Dlist *head1=NULL,*head2=NULL,*tail1=NULL,*tail2=NULL;
    if(argv[2][0]=='/'){
        create_div_list(&head1,&head2,&tail1,&tail2,num1,num2);
    }
    else{
        create_list(&head1,&head2,&tail1,&tail2,num1,num2);
    }
    print_list(head1);
    print_list(head2);
    char result_sign='+';
    switch(argv[2][0]){
        case '+':
            if(sign1==sign2 ){
                add(head1,head2,tail1,tail2,sign1);
            }
            else{
                result_sign='+';
                if(cmp>0){
                    result_sign=sign1;
                }
                else if(cmp<0){
                    result_sign=sign2;
                }
                sub(head1,head2,tail1,tail2,result_sign,argv);
            }
            printf("Addition completed successfully!\n");
        break;
        case '-':
            if(sign1!=sign2 ){
                add(head1,head2,tail1,tail2,sign1);
            }
            else{
                result_sign='+';
                if(cmp>0){
                    result_sign=(sign1=='+')?'+':'-';
                }
                else if(cmp<0){
                    result_sign=(sign1=='+')?'-':'+';
                }
                
                sub(head1,head2,tail1,tail2,result_sign,argv);  
            }
            printf("Substraction completed successfully!\n");
        break;
        case '*':
            if(sign1==sign2){
                result_sign='+';
            }
            else{
                 result_sign='-';
            }
            mul(head1,head2,tail1,tail2,result_sign);
            printf("Multiplication completed successfully!\n");
        break;
        case '/':
            if(sign1==sign2){
                result_sign='+';
            }
            else{
                 result_sign='-';
            }
            division(head1,head2,tail1,tail2,result_sign,argv);
            printf("Division completed successfully!\n");
        break;
        default:
        printf("Enter valid operator\n");

    }
    return 0;
}
int compare(char *num1,char *num2){
    int len1=strlen(num1);
    int len2=strlen(num2);
    if(len1 > len2)
        return 1;
    if(len1 < len2)
        return -1;
    int result = strcmp(num1, num2);
    if(result > 0)
        return 1;
    if(result < 0)
        return -1;
    return 0;
}