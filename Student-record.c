#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct student
{
    int roll;
    char name[50];
    float per;
    struct student *next;
}STD;
int add_end(STD **,int);
void delete(STD **);
void show(STD *);
void modify(STD **);
void rev_print(STD *);
void sort(STD **);
int load(STD **);
void save(STD *);
void exit_menu(STD *);
void s1_convert(char *);
int count(STD *);
void pause_screen();

//***************************************main menu**********************************************//
int main()
{
    system("clear");
    char m_op,op;
    int roll_no;
    STD *hptr=0;
    roll_no=load(&hptr);
    while(1)
    {
        printf("                   ||==========================================================||\n");
        printf("                   || *********************************************************||\n");
        printf("                   ||            * STUDENT RECORD MANAGEMENT SYSTEM *          ||\n");
        printf("                   || *********************************************************||\n");
        printf("                   || * [A] Add New Student Record                             ||\n");
        printf("                   || * [D] Delete Student Record                              ||\n");
        printf("                   || * [M] Modify Student Record                              ||\n");
        printf("                   || * [S] Show All Student Records                           ||\n");
        printf("                   || * [T] Sort Student Records                               ||\n");
        printf("                   || * [R] Reverse Student Records                            ||\n");
        printf("                   || * [V] Save Records                                       ||\n");
        printf("                   || * [E] Exit Program                                       ||\n");
        printf("                   || *********************************************************||\n");  
        printf("                   ||==========================================================||\n");
       scanf(" %c",&m_op);
        switch (m_op)
        {
            case 'A':
            case 'a':
                do{
                    roll_no=add_end(&hptr,roll_no);
                    printf("do you want to add another record(y/n)\n");
                    scanf(" %c",&op);
                }while((op=='y')||(op=='Y'));
                pause_screen();
                break;
            case 'D':
            case 'd':
                delete(&hptr);
                pause_screen();
                break;
            case 'm':
            case 'M':
                modify(&hptr);
                pause_screen();
                break;
            case 'T':
            case 't':
                sort(&hptr);
                pause_screen();
                break;
            case 'R':
            case 'r':
                rev_print(hptr);
                pause_screen();
                break;
            case 'V':
            case 'v':
                save(hptr);
                pause_screen();
                break;
            case 'S':
            case 's':
                show(hptr);
                pause_screen();
                break;
            case 'E':
            case 'e':
                exit_menu(hptr);
                break;
            default:
                printf("invalid option\n");
                break;
        }
    }
}
//*********************************************Add menu************************************//
int add_end(STD **ptr,int n)
{
    int j;
    char s[49];
    STD *temp=(STD *)malloc(sizeof(STD));
    temp->roll=n;
    printf("roll %d:- Enter name :- ",n);
    scanf(" %[^\n]",temp->name);
add_name:
    j=0;
    strcpy(s,temp->name);
    while(s[j]!='\0')
    {
        if(s[j]==' ')
        {
            printf("Spaces are not allowed\nRe-enter the name\n");
            scanf(" %[^\n]",temp->name);
            goto add_name;
        }
        else
            j++;
    }
    printf("Enter percentage of the student:- ");

add_percentage:
    if((scanf(" %f",&temp->per))!=1)
    {
        printf("Invalid input!!!\nEnter numbers only\n");
        while(getchar() !='\n');
        goto add_percentage;
    }
    else if((temp->per <0 ) || (temp->per > 100))
    {
        printf("Percentage must in between the 0-100\n");
        printf("Re-Enter percentage\n");
        goto add_percentage;
    }
    if(*ptr==0)
    {
        temp->next=*ptr;
        *ptr=temp;
    }
    else 
    {
        STD *last=*ptr;
        while(last->next !=0)
            last= last->next;
        temp->next=last->next;
        last->next=temp;
    }

    return n+1;
}
//*********************************************DELETE menu************************************//
void delete(STD **ptr)
{
    if(*ptr == NULL)
    {
        printf("No records available to delete\n");
        return;
    }
    char del_op;
    int roll_no;
    while(1)
    {
        printf("*********************************************************\n");
        printf("*%-14s %-40s*\n"," ","DELETE STUDENT RECORD");
        printf("*********************************************************\n");
        printf("*%-55s*\n"," [R] Delete by Roll Number");
        printf("*%-55s*\n"," [N] Delete by Student Name");
        printf("*%-55s*\n"," [B] Back to Main Menu");
        printf("*********************************************************\n");
        scanf(" %c",&del_op);

        if((del_op=='R')||(del_op=='r')||(del_op=='N')||(del_op=='n')||(del_op=='B')||(del_op=='b'))
        {
            switch (del_op)
            {
                case 'r':
                case 'R':
                    {
                        STD *temp = *ptr, *prv = NULL;
                        printf("Enter roll number to delete\n");
                        if(scanf(" %d",&roll_no)!=1)
                        {
                            printf(" invalid roll number\n");
                            return;
                        }

                        while(temp != 0)
                        {
                            if(roll_no == temp->roll)
                            {
                                char roll_op;
                                printf("%d %s %.2f\n",temp->roll, temp->name, temp->per);
                                while(1)
                                {
                                    printf("Confirm to delete the record(y/n)\n");
                                    scanf(" %c",&roll_op);
                                    if((roll_op=='y')||(roll_op=='Y'))
                                    {
                                        if(temp == *ptr)
                                            *ptr = temp->next;
                                        else
                                            prv->next = temp->next;
                                        free(temp);
                                        temp = NULL;
                                        printf("The record is deleted\n");
                                        return;
                                    }
                                    else if((roll_op=='n')||(roll_op=='N'))
                                    {
                                        printf("Record deletion is canceled\n");
                                        printf("Returning back to main menu\n");
                                        return;
                                    }
                                    else
                                        printf("Enter a valid option (Y/N)\n");
                                }
                            }
                            prv = temp;
                            temp = temp->next;
                        }
                        if(temp == NULL)
                            printf("Record is not found, Returning to the main menu\n");
                        return;
                    }

                case 'N':
                case 'n':
                    {
                        STD *temp = *ptr, *prv = NULL, *match = NULL;
                        int c, found = 0;
                        char s1[49], s2[49], n_op;

                        printf("Enter a name to delete\n");
                        scanf(" %48s",s1);
                        s1_convert(s1);

                        while(temp != 0)
                        {
                            strcpy(s2,temp->name);
                            s1_convert(s2);
                            c = strcmp(s1,s2);
                            if(c == 0)
                            {
                                printf("%d %s %.2f\n",temp->roll, temp->name, temp->per);
                                match = temp;
                                found++;
                            }
                            temp = temp->next;
                        }

                        if(found == 0)
                        {
                            printf("Record is not found, Returning to the main menu\n");
                            return;
                        }

                        if(found > 1)
                        {
                            printf("Multiple records found. Enter roll number to delete:\n");
                            if(scanf(" %d",&roll_no)!=1)
                            {
                                printf("invalid roll number \n");
                                return;
                            } 
                            temp=*ptr;
                            while(temp!=0)
                            {
                                if(temp->roll==roll_no) 
                                {
                                    strcpy(s2,temp->name);
                                    s1_convert(s2);
                                    c = strcmp(s1,s2);
                                    if(c == 0)
                                     {
                                         break;
                                     }
                                     else
                                     {
                                         printf("the roll number does not present in the above given roll numbers\n");
                                         return;
                                     }
                                }
                                else
                                    temp= temp->next;
                            }
                        }
                        else
                        {
                            roll_no = match->roll;
                        }

                        temp = *ptr;
                        prv = NULL;
                        while(temp != 0)
                        {
                            if(temp->roll == roll_no)
                            {
                                while(1)
                                {
                                    printf("Confirm to delete %d %s (Y/N)\n",temp->roll, temp->name);
                                    scanf(" %c",&n_op);
                                    if((n_op=='y')||(n_op=='Y'))
                                    {
                                        if(temp == *ptr)
                                            *ptr = temp->next;
                                        else
                                            prv->next = temp->next;
                                        free(temp);
                                        temp = NULL;
                                        printf("The record is deleted\n");
                                        return;
                                    }
                                    else if((n_op=='n')||(n_op=='N'))
                                    {
                                        printf("Record deletion is canceled\n");
                                        
                                        printf("Returning back to main menu\n");
                                        return;
                                    }
                                    else
                                        printf("Enter a valid option (Y/N)\n");
                                }
                            }
                            prv = temp;
                            temp = temp->next;
                        }
                        printf("Invalid roll number entered\n");
                        return;
                    }

                default:
                    return;
            }
        }
        else
            printf("Invalid option\n");
    }
}
//****************************************************Modify menu*************************************//
void modify(STD **ptr)
{
    STD *temp=*ptr;
    if(*ptr==0)
    {
        printf("no records found to modify,\n");
        return;
    }

    char mod_op, mr_op;
    int roll_no;
    printf("*********************************************************\n");
    printf("*%-14s %-41s*\n"," ","MODIFY STUDENT RECORD");
    printf("*********************************************************\n");
    printf("*%-14s %-41s*\n"," "," [R] Search by Roll Number");
    printf("*%-14s %-41s*\n"," "," [N] Search by Student Name");
    printf("*%-14s %-41s*\n"," "," [B] Back to Main Menu");
    printf("*********************************************************\n");

    printf("Enter ur option\n");
    scanf(" %c",&mod_op);
    if((mod_op=='R')||(mod_op=='r'))
    {
        printf("Enter roll number\n");
        if(scanf(" %d",&roll_no)!=1)
        {
            printf("invalid roll number\n");
            return;
        }
        while(temp!=0)
        {
            if(roll_no==temp->roll)
            {
                int j;
                char s[49];
                printf("%d %s %.2f\n",temp->roll, temp->name, temp->per);
                printf("*********************************************************\n");
                printf("*%-10s %-45s\n*"," ","MODIFY STUDENT RECORD OPTIONS");
                printf("*********************************************************\n");
                printf("*%-14s %-41s*\n"," ","[N] Modify Student Name");
                printf("*%-14s %-41s*\n"," ","[P] Modify Percentage");
                printf("*%-14s %-41s*\n"," ","[B] Back ");
                printf("*********************************************************\n");
                printf("Enter your option\n");
                scanf(" %c",&mr_op);
                if((mr_op=='n')||(mr_op=='N'))
                {
                    char yn;
                    printf("Enter a new name\n");
                    scanf(" %[^\n]",s);
mod_name:
                    j=0;
                    while(s[j]!='\0')
                    {
                        if(s[j]==' ')
                        {
                            printf("Spaces are not allowed\nRe-enter the name\n");
                            scanf(" %[^\n]",s);
                            goto mod_name;
                        }
                        else
                            j++;
                    }
                    printf("Are you sure to update name(Y/N)\n");
                    scanf(" %c",&yn);

                    if((yn=='Y')||(yn=='y'))
                    {
                        strcpy(temp->name,s);
                        printf("Name updated successfully\n");
                    }
                    else if((yn=='n')||(yn=='N'))
                    {
                        printf("Name updation cancelled\n");
                    }
                    else
                        printf("Enter y/n\n");
                }
                else if ((mr_op=='p')||(mr_op=='P'))
                {
                    float p;
                    char yn;
                    printf("Enter new percentage\n");
mod_percentage:
                    if((scanf(" %f",&p))!=1)
                    {
                        printf("Invalid input, Enter numbers only\n");
                        while(getchar()!='\n');
                        goto mod_percentage;
                    }
                    else if((p <0 ) || (p > 100))
                    {
                        printf("Percentage must in between the 0-100\n");
                        printf("Re-Enter new percentage\n");
                        goto mod_percentage;
                    }
                    printf("Are u sure to update the percentage\n");
                    scanf(" %c",&yn);
                    if((yn=='Y')||(yn=='y'))
                    {
                        temp->per=p;
                        printf("Percentage updated successfully\n");
                    }
                    else if((yn=='n')||(yn=='N'))
                        printf("Percentage updation cancelled\n");
                    else
                        printf("Enter y/n\n");
                }
                else if((mr_op=='B')||(mr_op=='b'))
                    return;
                else
                    printf("Invalid option\n");
                return;
            }
            else
                temp=temp->next;
        }
        if (temp==NULL)
            printf("record not found\n");
    }
    else if((mod_op=='N')||(mod_op=='n'))
    {
        STD *temp=*ptr, *match=NULL;
        int c, j, found=0;
        char s1[49], s2[49], s[49], mn_op;

        printf("Enter a name to search\n");
        scanf(" %48s", s1);
        s1_convert(s1);

        while(temp!=0)
        {
            strcpy(s2, temp->name);
            s1_convert(s2);
            c=strcmp(s1, s2);
            if(c==0)
            {
                printf("%d %s %.2f\n", temp->roll, temp->name, temp->per);
                match=temp;
                found++;
            }
            temp=temp->next;
        }

        if(found==0)
        {
            printf("record not found\n");
            return;
        }

        if(found > 1)
        {
            printf("Multiple records found. Enter roll number to modify:\n");
            if(scanf(" %d", &roll_no)!=1)
            {
                printf("invalid roll number\n");
                while(getchar()!='\n');
                return;
            }
            temp=*ptr;
            while(temp!=0)
            {
                if(temp->roll==roll_no)
                {
                    strcpy(s2, temp->name);
                    s1_convert(s2);
                    c=strcmp(s1, s2);
                    if(c==0)
                    {
                        break;
                    }
                    else
                    {
                        printf("the roll number does not present in the above given roll numbers\n");
                        return;
                    }
                }
                else
                    temp=temp->next;
            }
            if(temp==0)
            {
                printf("record not found\n");
                return;
            }
        }
        else
        {
            roll_no = match->roll;
        }

        temp=*ptr;
        while(temp!=0)
        {
            if(roll_no==temp->roll)
            {
                printf("%d %s %.2f\n", temp->roll, temp->name, temp->per);
                printf("*********************************************************\n");
                printf("*%-10s %-45s\n*"," ","MODIFY STUDENT RECORD OPTIONS");
                printf("*********************************************************\n");
                printf("*%-14s %-41s*\n"," ","[N] Modify Student Name");
                printf("*%-14s %-41s*\n"," ","[P] Modify Percentage");
                printf("*%-14s %-41s*\n"," ","[B] Back ");
                printf("*********************************************************\n");
                printf("Enter your option\n");
                scanf(" %c", &mn_op);
                if((mn_op=='n')||(mn_op=='N'))
                {
                    char yn;
                    printf("Enter a new name\n");
                    scanf(" %[^\n]", s);
mod_name2:
                    j=0;
                    while(s[j]!='\0')
                    {
                        if(s[j]==' ')
                        {
                            printf("Spaces are not allowed\nRe-enter the name\n");
                            scanf(" %[^\n]", s);
                            goto mod_name2;
                        }
                        else
                            j++;
                    }
                    printf("Are you sure to update name(Y/N)\n");
                    scanf(" %c", &yn);

                    if((yn=='Y')||(yn=='y'))
                    {
                        strcpy(temp->name, s);
                        printf("Name updated successfully\n");
                    }
                    else if((yn=='n')||(yn=='N'))
                    {
                        printf("Name updation cancelled\n");
                    }
                    else
                        printf("Enter y/n\n");
                }
                else if ((mn_op=='p')||(mn_op=='P'))
                {
                    float p;
                    char yn;
                    printf("Enter new percentage\n");
Mod_percentage:
                    if((scanf(" %f", &p))!=1)
                    {
                        printf("Invalid input, Enter numbers only\n");
                        while(getchar()!='\n');
                        goto Mod_percentage;
                    }
                    else if((p <0 ) || (p > 100))
                    {
                        printf("Percentage must in between the 0-100\n");
                        printf("Re-Enter new percentage\n");
                        goto Mod_percentage;
                    }

                    printf("Are u sure to update the percentage\n");
                    scanf(" %c", &yn);
                    if((yn=='Y')||(yn=='y'))
                    {
                        temp->per=p;
                        printf("Percentage updated successfully\n");
                    }
                    else if((yn=='n')||(yn=='N'))
                        printf("Percentage updation cancelled\n");
                    else
                        printf("Enter y/n\n");
                }
                else if((mn_op=='B')||(mn_op=='b'))
                    return;
                else
                    printf("Invalid option\n");
                return;
            }
            else
                temp=temp->next;
        }
        if(temp==NULL)
            printf("record not found\n");
        return;
    }

    else if((mod_op=='B')||(mod_op=='b'))
    {
        return;
    }
    else
    {
        printf("Invalid option\n");
    }
}
//************************************************Load menu********************************************//
int load(STD **ptr)
{
    int roll_no=101;

    FILE *fp=fopen("student.txt","r");
    if (fp==NULL)
    {
        printf(" new database will be created after saving\n");
        return roll_no;
    }
    int roll;
    char name[49];
    float per;
    while (fscanf(fp, "%d %48s %f", &roll, name, &per) == 3)
    {
        STD *temp = (STD *)malloc(sizeof(STD));
        if (temp == NULL)
            break;
        temp->roll = roll;
        strcpy(temp->name, name);
        temp->per = per;
        if(*ptr==0)
        {
            temp->next=*ptr;
            *ptr=temp;
        }
        else
        {
            STD *last=*ptr;
            while(last->next !=0)
                last= last->next;
            temp->next=last->next;
            last->next=temp;
        }

        if (roll >= roll_no)
            roll_no = roll + 1;
    }
    fclose(fp);
    return roll_no;
}
//***********************************************************save menu********************************************//
void save(STD *ptr)
{
    FILE *fp = fopen("student.txt", "w");
    if (fp == NULL)
    {
        printf("Failed to open student.txt for saving.\n");
        return;
    }

    while (ptr != NULL)
    {
        fprintf(fp, "%d %s %.2f\n", ptr->roll, ptr->name, ptr->per);
        ptr = ptr->next;
    }

    if (fclose(fp) != 0)
    {
        printf("Failed to close student.txt properly.\n");
        return;
    }

    printf("Records saved successfully.\n");
}
//************************************************ show meny=u***********************************************//
void show(STD *ptr)
{
    int count=0;
    if(ptr==NULL)
    {
        printf("No records available\n");
        return;
    }
    printf("===================================================================\n");
    printf("| %-8s | %-28s | %-8s |\n", "Roll No", "Student Name", "Percentage");
    printf("===================================================================\n");
    while(ptr!=0)
    {
        printf("| %-8d | %-28s | %6.2f%%   |\n",ptr->roll, ptr->name, ptr->per);
        printf("=================================================================\n");

        count++;
        ptr=ptr->next;
    }
        printf("Total record=%d\n",count);
}
//***********************************************************rev menu*******************************//
void rev_print(STD *ptr)
{
    STD *temp=ptr;
    if(ptr==NULL)
    {
         printf("No records available\n");
         return;
    }

    int c,i,j;
    c=count(ptr);
    printf("===================================================================\n");
    printf("| %-8s | %-28s | %-8s |\n", "Roll No", "Student Name", "Percentage");
    printf("===================================================================\n");

    for(i=0; i<c; i++)
    {
        ptr=temp;
        for(j=0; j<c-1-i; j++)
            ptr=ptr->next;

        printf("| %-8d | %-28s | %6.2f%%   |\n",ptr->roll, ptr->name, ptr->per);
        printf("=================================================================\n");
    }

    if (c==0)
        printf("No records available\n");
    else
        printf("Total record=%d\n",c);
}

void sort(STD **ptr)
{
    int c,i,j;
    char s_op;
    printf("*********************************************************\n");
    printf("*%-15s %-38s*\n"," ","SORT STUDENT RECORDS ");
    printf("*********************************************************\n");
    printf("*%-53s\n","[N] Sort by Student Name ");
    printf("*%-53s\n","[P] Sort by Percentage");
    printf("*%-53s\n"," [B] Back to Main Menu");
    printf("*********************************************************\n");
    printf("Enter your option...");
    scanf(" %c",&s_op);
    printf("\n");

    if((s_op=='b')||(s_op=='B'))
        return;

    c=count(*ptr);
    if (c == 0)
    {
        printf("No records available\n");
        return;
    }

    if((s_op=='p')||(s_op=='P'))
    {
        STD **p=(STD **)malloc(c*sizeof(STD *));
        STD *buf;
        STD *temp=*ptr;
        for(i=0; i<c; i++)
        {
            p[i]=temp;
            temp=temp->next;
        }

        for(i=0; i<c-1; i++)
        {
            for(j=i+1; j<c; j++)
            {
                if(p[i]->per < p[j]->per)
                {
                    buf=p[i];
                    p[i]=p[j];
                    p[j]=buf;
                }
            }
        }
        printf("=================================================================\n");
        printf("| %-8s | %-28s | %-15s |\n", "Roll No", "Student Name", "Percentage");
        printf("=================================================================\n");
        for (i = 0; i < c; i++)
        {
            printf("| %-8d | %-28s | %6.2f%%         |\n", p[i]->roll, p[i]->name, p[i]->per);
            printf("=================================================================\n");
        }
        printf("Total record=%d\n", c);

        free(p);
    }
    else if((s_op=='n')||(s_op=='N'))
    {
        STD **p = (STD **)malloc(c * sizeof(STD *));
        STD *buf;
        STD *temp = *ptr;
        char s1[49], s2[49];

        for (i = 0; i < c; i++)
        {
            p[i] = temp;
            temp = temp->next;
        }

        for (i = 0; i < c - 1; i++)
        {
            for (j = i + 1; j < c; j++)
            {
                strcpy(s1, p[i]->name);
                strcpy(s2, p[j]->name);
                s1_convert(s1);
                s1_convert(s2);

                if (strcmp(s1, s2) > 0)
                {
                    buf = p[i];
                    p[i] = p[j];
                    p[j] = buf;
                }
            }
        }

        printf("=================================================================\n");
        printf("| %-8s | %-28s | %-15s |\n", "Roll No", "Student Name", "Percentage");
        printf("=================================================================\n");
        for (i = 0; i < c; i++)
        {
            printf("| %-8d | %-28s | %6.2f%%         |\n", p[i]->roll, p[i]->name, p[i]->per);
            printf("=================================================================\n");
        }
        printf("Total record=%d\n", c);

        free(p);
    }
    else
        printf("Invalid option\n");
}
//******************************************************************************exit menu********************************************************//
void exit_menu(STD *ptr)
{
    char e_op;
    printf("*********************************************************\n");
    printf("*%-16s %-38s*\n"," ","EXIT CONFIRMATION");
    printf("*********************************************************\n");
    printf("*%-55s*\n"," [S] Save Changes and Exit");
    printf("*%-55s*\n"," [E] Exit Without Saving");
    printf("*%-55s*\n"," [C] Cancel");
    printf("*********************************************************\n");
    scanf(" %c",&e_op);
    switch (e_op)
    {
        case 's':
        case 'S':
            save(ptr);
            exit(0);

        case 'E':
        case 'e':
            printf("Exiting without saving the data\n");
            exit(0);

        case 'c':
        case 'C':
        	printf("Canceling\n");
            	return;
	default:
                printf("invalid option\n");
                break;
            
    }
}

int count(STD *ptr)
{
    int c=0;
    while(ptr!=0)
    {
        c++;
        ptr=ptr->next;
    }
    return c;
}

void s1_convert(char *s1)
{
    int i=0;
    while(s1[i]!='\0')
    {
        if((s1[i]>='a') && (s1[i]<='z'))
            s1[i]=s1[i]-32;
        i++;
    }
}

void pause_screen()
{
    while(getchar() != '\n');
    printf("Press Enter to continue.....");
    fflush(stdout);
    while(getchar() != '\n');
}
