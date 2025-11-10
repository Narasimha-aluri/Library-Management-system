#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct  details
{
    char bookname[100];
    char author[100];
    int pages;
    float price;
};
void addbook();
void displaybooks();
void update();
void delete();
void generate();
void quit();
void booksuggestions();
int main(){
    printf("\n");
    printf("\t\t\t\tYou can choose any of these options::\n");
    printf("\n\n");
    printf("\t1.add the book record\n2.to display all books details\n3.update the book details\n4.delete the book details\n5.generation of the report\n6.book suggestions\n7.exit\n");
    int choice;
    printf("Enter the choice::");
    scanf("%d",&choice);
    if(choice==1){
        addbook();
    }
    else if(choice==2){
         displaybooks();
     }
     else if(choice==3){
             update();
     }
    else if(choice==4){
         delete();
     }
    else if(choice==5){
         generate();
     }
    else if(choice==6){
        booksuggestions();
     }
    else if(choice==7){
        quit();
     }   
    else{
        printf("invalid input");
    }
}

void addbook() {
    int countofbooks;
    printf("\nhow many books do you want to enter::");
    scanf("%d",&countofbooks);
    printf("\n");

    for(int i=0;i< countofbooks;i++){
    struct details d1;
    FILE *p=fopen("library.txt", "a");
    if (p==NULL) {
        printf("Error in opening file!\n");
        return;
    }
    printf("Enter the book name:");
    scanf(" %[^\n]",d1.bookname);
    printf("Enter the author name: ");
    scanf(" %[^\n]",d1.author);
    printf("Enter number of pages: ");
    scanf("%d",&d1.pages);
    printf("Enter book price: ");
    scanf("%f",&d1.price);
    fprintf(p, "%s|%s|%d|%f\n", d1.bookname, d1.author, d1.pages, d1.price);
    fclose(p);
}
    printf("Book details saved successfully!\n");
}

void displaybooks(){
                FILE *p=fopen("library.txt","r");
                if(p==NULL){
                    printf("error in opening");
                    return;
                }
                struct details d1;
                while (fscanf(p, "%[^|]|%[^|]|%d|%f\n", d1.bookname, d1.author, &d1.pages, &d1.price)!=EOF) {
                printf("%s %s %d %.2f\n", d1.bookname, d1.author, d1.pages, d1.price);
                }
                fclose(p);    
    }
void update(){
    FILE *fp,*temp;
    struct details d1;
    char book[100];
    int found = 0;
    fp=fopen("library.txt","r");
    temp=fopen("temp.txt","w");
    if (fp==NULL||temp==NULL) {
        printf("Error in opening file!\n");
        return;
    }
    printf("Enter the book name to update:");
    scanf(" %[^\n]",book);
    while(fscanf(fp,"%[^|]|%[^|]|%d|%f\n", d1.bookname, d1.author, &d1.pages, &d1.price) != EOF) {
        if(strcmp(d1.bookname,book)==0) {
            found=1;
            printf("\nCurrent details of %s:\n", d1.bookname);
            printf("Author: %s | Pages: %d | Price: %.2f\n", d1.author, d1.pages, d1.price);
            printf("\nEnter new details:\n");
            printf("Enter new author name: ");
            scanf(" %[^\n]", d1.author);
            printf("Enter new pages: ");
            scanf("%d", &d1.pages);
            printf("Enter new price: ");
            scanf("%f", &d1.price);
            printf("\nRecord updated successfully!\n");
        }
        fprintf(temp, "%s|%s|%d|%f\n", d1.bookname, d1.author, d1.pages, d1.price);
    }
    fclose(fp);
    fclose(temp);
    if (!found) 
        printf("\nBook '%s' not found in records.\n", book);
    remove("library.txt");
    rename("temp.txt", "library.txt");
}

void delete() {
    struct details d1;
    char name[50];
    int found = 0;
    FILE *p = fopen("library.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (p==NULL||temp==NULL) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter the book name that you want to delete: ");
    scanf(" %[^\n]",name);
    while (fscanf(p,"%[^|]|%[^|]|%d|%f\n",d1.bookname,d1.author,&d1.pages,&d1.price)!=EOF) {
        if (strcmp(name,d1.bookname)==0){
            found=1;
            printf("\nBook '%s' deleted successfully!\n", name);
        } else {
            fprintf(temp,"%s|%s|%d|%f\n",d1.bookname,d1.author,d1.pages,d1.price);
        }
    }
    fclose(p);
    fclose(temp);
    if(!found){
        printf("\nBook '%s' not found in the records.\n", name);
    }
    remove("library.txt");
    rename("temp.txt", "library.txt");
}

void generate() {
    struct details d1;
    int totalbooks=0;
    int totalpages=0;
    float totalvalue=0;
    FILE *p=fopen("library.txt", "r");
    if (p==NULL) {
        printf("Error opening file!\n");
        return;
    }
    while (fscanf(p,"%[^|]|%[^|]|%d|%f\n",d1.bookname,d1.author,&d1.pages,&d1.price)!=EOF){
        totalbooks++;
        totalpages=totalpages+d1.pages;
        totalvalue=totalvalue+d1.price;
    }
    printf("\n\n%d is the total books available in library\n",totalbooks);
    printf("%d is the total pages in library\n",totalpages);
    printf("%.2f is the total value of all books\n\n",totalvalue);
    fclose(p);
}
void booksuggestions(){
    printf("choose the options::\n");
    printf("1.fiction books\t2.non-fiction books\t3.educational books\n");
    int option;
    printf("\nenter your option::");
    scanf("%d",&option);
    switch(option){
        case 1:
            printf("Harry Potter, Lord of the Rings, 1984, To Kill a Mockingbird\n");
            break;
        case 2:
            printf("Sapiens, Atomic Habits, The Power of Habit, Thinking Fast and Slow\n");
            break;
        case 3:
            printf("Introduction to Algorithms, Clean Code, C Programming Language, SICP\n");
            break;
        default:
            printf("invalid input\n");
    }
}
void quit(){
    char quit[10];
    printf("DO YOU WANT TO EXIT FROM HERE REALLY(yes/no)");
    scanf("%s",quit);
    if(strcmp(quit,"yes")==0){
        printf("\t\t\t\t\t OK!!all data is fine.\n");
        printf("\t\t\t\t\t you can go now fine bye::");
    }
}
