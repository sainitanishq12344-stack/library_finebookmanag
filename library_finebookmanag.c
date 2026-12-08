#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>//need to see that things in further upgradation
struct Book{
    int id;
    char title[100];
    char author[100];
    int isissued;
    time_t issued_date;
    time_t return_date;
    struct Book *next;
};
struct Book *head=NULL;
void addbook(){
    struct Book *newbook;
    
    newbook=(struct Book *)malloc(sizeof(struct Book));
    if(newbook==NULL){
        printf("memory allocation is failed !\n");
        return;
    }
    printf("enter the bookid: ");
    scanf("%d",&newbook->id);
    if(checkbookid(newbook->id)){
        printf("book is already existed\n");
        free(newbook);
        return;
    }
    printf("enter the author name: ");
    scanf(" %99[^\n]", newbook->author);
    printf("enter the title name: ");
    scanf(" %99[^\n]", newbook->title);
    
    newbook->isissued=0;
    newbook->issued_date=0;
    newbook->return_date=0;
    newbook->next=head;
    head=newbook;
    printf("book is added succesfully!\n"); 
     
}

void displaybook(){
    struct Book *temp;
    if(head==NULL){
        printf("book is empty\n");
        return;
    }
    temp=head;
    while(temp!=NULL){
        printf("Book ID: %d\n", temp->id);
        printf("Title: %s\n", temp->title);
        printf("Author: %s\n", temp->author);
        if(temp->isissued==0){
            printf("status:Available\n");
        }
        else{
            printf("status:issued\n");
        }
        temp=temp->next;
    }
}
void searchbook(){
    int searchid;
    struct Book *temp;
    printf("enter the bookid: ");
    scanf("%d",&searchid);
    temp=head;
    while(temp!=NULL){
        if(temp->id==searchid){
            printf("the book is founded\n");
            printf("Book ID: %d\n", temp->id);
            printf("Title: %s\n", temp->title);
            printf("Author: %s\n", temp->author);
            printf("status: %s\n",temp->isissued?"issued":"available");
            return;
        }
        else {
            temp=temp->next;
        }
    }
}
void issuebook(){
    int searchid;
    struct Book *temp;
    char date[30];
    printf("enter the id you want to issue:\n");
    scanf("%d",&searchid);
    temp=head;
    while(temp!=NULL){
        if(temp->id==searchid){
            if(temp->isissued==0){
                time(&temp->issued_date);
                strftime(date,sizeof(date),"%d-%m-%Y",localtime(&temp->issued_date));
                printf("book is issued successfully\n");
                temp->isissued=1;
            }
            else{
                printf("book is already issued\n");
            }
            return;
        }
        temp=temp->next;
    }
    printf("book is not found\n");
}
void returnbook(){
    int searchid;
    int days;
    int fine=0;
    struct Book *temp;
    char issued[30],returned[30];
    printf("enter the id you want to return:\n");
    scanf("%d",&searchid);
    temp=head;
    while(temp!=NULL){
        if(temp->id==searchid){
            if(temp->isissued == 1){
                time(&temp->return_date);
                days=(int)(difftime(temp->return_date,
                    temp->issued_date)/86400);
                if(days>7){
                    fine=(days-7)*5;
                }
                strftime(issued,sizeof(issued),"%d-%m-%y",
                localtime(&temp->issued_date));
                strftime(returned,sizeof(returned),"%d-%m-%Y",
                localtime(&temp->return_date));
                printf("Book id: %d\n",temp->id);
                printf("issue date:%s\n",issued);
                printf("return date:%s\n",returned);
                printf("days borrowed: %d\n",days);
                printf("total fine: %d\n",fine);
                temp->isissued=0;
                printf("book returned successfully\n");
            }
            else{
                printf("the book is not issued yet\n");
            }
            return;
        }
        temp=temp->next;
    }
    printf("book not found\n");
}
void sortbook() {
    struct Book *temp;
    struct Book *index;
    int swapid,swapstatus;
    char swaptitle[100];
    char swapauthor[100];
    time_t swapissued, swapreturn;
    
    if (head == NULL || head->next == NULL) {
        printf("Not enough books to sort.\n");
        return;
    }
    temp = head;
    while (temp != NULL) {
        index = temp->next;
        while (index != NULL) {
            if (temp->id > index->id) {
                swapid = temp->id;
                temp->id = index->id;
                index->id = swapid;
                strcpy(swaptitle, temp->title);
                strcpy(temp->title, index->title);
                strcpy(index->title, swaptitle);
                strcpy(swapauthor, temp->author);
                strcpy(temp->author, index->author);
                strcpy(index->author, swapauthor);
                swapstatus = temp->isissued;
                temp->isissued = index->isissued;
                index->isissued = swapstatus;
                swapissued = temp->issued_date;
                temp->issued_date = index->issued_date;
                index->issued_date = swapissued;
                swapreturn = temp->return_date;
                temp->return_date = index->return_date;
                index->return_date = swapreturn;
            }
            index = index->next;
        }
        temp = temp->next;
    }
    printf("Books sorted successfully!\n");
}
int checkbookid(int id){
    struct Book *temp=head;
    while(temp!=NULL){
        if(temp->id==id){
            return 1;//id existed
        }
        temp=temp->next;
    }
    return 0;//id is available
}
int main() {
    int choice;

    while(1) {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. Sort Books\n");
        printf("7. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                addbook();
                break;
            case 2:
                displaybook();
                break;
            case 3:
                searchbook();
                break;
            case 4:
                issuebook();
                break;
            case 5:
                returnbook();
                break;
            case 6:
                sortbook();
                break;
            case 7:
                printf("Exiting Library Management System...\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}