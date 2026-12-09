#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>//need to see that things in further upgradation
struct Date{
    int day;
    int month;
    int year;
};
struct Book{
    int id;
    char title[100];
    char author[100];
    int isissued;
    struct Date issued_date;
    struct Date return_date;
    struct Book *next;
};
struct Book *head=NULL;
int isLeapYear(int year) {
    if (year % 400 == 0)
        return 1;
    if (year % 100 == 0)
        return 0;
    if (year % 4 == 0)
        return 1;
    return 0;
}
int daysInMonth(int month, int year) {
    int days[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}
int validDate(struct Date d) {

    if (d.year < 1 || d.month < 1 || d.month > 12)
        return 0;

    if (d.day < 1 || d.day > daysInMonth(d.month, d.year))
        return 0;

    return 1;
}
long dateToDays(struct Date d) {
    long total = 0;
    for (int y = 1; y < d.year; y++) {
        total += isLeapYear(y) ? 366 : 365;
    }
    for (int m = 1; m < d.month; m++) {
        total += daysInMonth(m, d.year);
    }
    total += d.day;
    return total;
}
int checkbookid(int id);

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
    newbook->issued_date=(struct Date){0,0,0};
    
    newbook->return_date=(struct Date){0,0,0};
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
            printf("Issue Date: %02d-%02d-%04d\n",
                   temp->issued_date.day,
                   temp->issued_date.month,
                   temp->issued_date.year);
        }
        if (temp->return_date.year != 0) {
            printf("Last Return Date: %02d-%02d-%04d\n",
                   temp->return_date.day,
                   temp->return_date.month,
                   temp->return_date.year);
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
void issuebook() {
    int searchid;
    struct Book *temp;
    printf("Enter the id you want to issue:\n");
    scanf("%d", &searchid);
    temp = head;
    while (temp != NULL) {
        if (temp->id == searchid) {
            if (temp->isissued == 0) {
                printf("Enter issue date (DD-MM-YYYY): ");

                scanf("%d-%d-%d",
                      &temp->issued_date.day,
                      &temp->issued_date.month,
                      &temp->issued_date.year);
                if (!validDate(temp->issued_date)) {
                    printf("Invalid date!\n");
                    return;
                }
                printf("Book issued successfully!\n");
                temp->isissued = 1;
            }
            else {
                printf("Book is already issued.\n");
            }
            return;
        }
        temp = temp->next;
    }
    printf("Book is not found.\n");
}
void returnbook() {
    int searchid;
    long days;
    int fine = 0;
    struct Book *temp;
    printf("Enter the id you want to return:\n");
    scanf("%d", &searchid);
    temp = head;
    while (temp != NULL) {
        if (temp->id == searchid) {
            if (temp->isissued == 1) {
                printf("Enter return date (DD-MM-YYYY): ");
                scanf("%d-%d-%d",
                      &temp->return_date.day,
                      &temp->return_date.month,
                      &temp->return_date.year);
                if (!validDate(temp->return_date)) {
                    printf("Invalid return date!\n");
                    return;
                }
                days = dateToDays(temp->return_date)
                     - dateToDays(temp->issued_date);
                if (days < 0) {
                    printf("Return date cannot be before issue date!\n");
                    return;
                }
                if (days > 7) {
                    fine = (days - 7) * 5;
                }
                printf("Book id: %d\n", temp->id);
                printf("Issue date: %02d-%02d-%04d\n",
                       temp->issued_date.day,
                       temp->issued_date.month,
                       temp->issued_date.year);
                printf("Return date: %02d-%02d-%04d\n",
                       temp->return_date.day,
                       temp->return_date.month,
                       temp->return_date.year);
                printf("Days borrowed: %ld\n", days);
                printf("Total fine: %d\n", fine);
                temp->isissued = 0;
                printf("Book returned successfully!\n");
            }
            else {
                printf("The book is not issued yet.\n");
            }
            return;
        }
        temp = temp->next;
    }
    printf("Book not found.\n");
}
void sortbook() {
    struct Book *temp;
    struct Book *index;
    int swapid,swapstatus;
    char swaptitle[100];
    char swapauthor[100];
    struct Date swapissued, swapreturn;
    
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