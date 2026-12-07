#include <stdio.h>
#include <string.h>

#define MAXC 5      /* courses available */
#define MAXS 10     /* students */
#define MAXREG 5    /* max courses per student */
#define MAXW 5      /* waiting list size */

struct Course {
    int id; char name[30]; int credits;
    int seats, filled;
    int wait[MAXW], wcount;      /* waiting list (student ids) */
};
struct Student { int id; int cnt; int cid[MAXREG]; };

struct Course c[MAXC] = {
    {101,"Data Science",4,2,0},{102,"Cyber Security",3,1,0},
    {103,"Cloud Computing",3,2,0},{104,"Robotics",2,1,0},
    {105,"Machine Learning",4,2,0}};
struct Student s[MAXS];
int ns = 0;

int findC(int id){ for(int i=0;i<MAXC;i++) if(c[i].id==id) return i; return -1; }
int findS(int id){ for(int i=0;i<ns;i++) if(s[i].id==id) return i; return -1; }
int has(int si,int cid){ for(int i=0;i<s[si].cnt;i++) if(s[si].cid[i]==cid) return 1; return 0; }

void listCourses(){
    printf("\nID   Course             Cr  Left  Wait\n");
    for(int i=0;i<MAXC;i++)
        printf("%d  %-18s %-4d%-6d%d\n", c[i].id,c[i].name,c[i].credits,
               c[i].seats-c[i].filled,c[i].wcount);
}
void addCourse(int si,int ci){ s[si].cid[s[si].cnt++] = c[ci].id; c[ci].filled++; }

void registerStudent(){
    int sid,cid; printf("Student ID: "); scanf("%d",&sid);
    int si = findS(sid);
    if(si<0){ if(ns==MAXS){printf("Student limit reached.\n");return;}
              si=ns++; s[si].id=sid; s[si].cnt=0; }
    printf("Course ID: "); scanf("%d",&cid);
    int ci = findC(cid);
    if(ci<0)               { printf("Invalid course ID.\n"); return; }
    if(has(si,cid))        { printf("Already registered.\n"); return; }
    if(s[si].cnt==MAXREG)  { printf("Limit of 5 courses reached.\n"); return; }
    if(c[ci].filled<c[ci].seats){
        addCourse(si,ci);
        printf("Registered for %s.\n",c[ci].name);
    } else if(c[ci].wcount<MAXW){
        c[ci].wait[c[ci].wcount++] = sid;
        printf("Course full. Added to waiting list (position %d).\n",c[ci].wcount);
    } else printf("Course and waiting list are full.\n");
}
void dropCourse(){
    int sid,cid; printf("Student ID: "); scanf("%d",&sid);
    printf("Course ID: "); scanf("%d",&cid);
    int si=findS(sid), ci=findC(cid);
    if(si<0||ci<0||!has(si,cid)){ printf("Not registered in that course.\n"); return; }
    for(int i=0;i<s[si].cnt;i++) if(s[si].cid[i]==cid){
        s[si].cid[i]=s[si].cid[--s[si].cnt]; break; }
    c[ci].filled--;
    printf("Dropped %s. Seat freed.\n",c[ci].name);
    while(c[ci].wcount>0){                       /* promote from waiting list */
        int w=c[ci].wait[0];
        for(int i=1;i<c[ci].wcount;i++) c[ci].wait[i-1]=c[ci].wait[i];
        c[ci].wcount--;
        int wi=findS(w);
        if(wi>=0 && s[wi].cnt<MAXREG && !has(wi,cid)){
            addCourse(wi,ci);
            printf("Student %d moved from waiting list to %s.\n",w,c[ci].name);
            break;
        }
    }
}
void printStudent(){
    int sid,total=0; printf("Student ID: "); scanf("%d",&sid);
    int si=findS(sid);
    if(si<0||s[si].cnt==0){ printf("No courses found.\n"); return; }
    printf("\nCourses of student %d:\n",sid);
    for(int i=0;i<s[si].cnt;i++){
        int ci=findC(s[si].cid[i]);
        printf("  %d  %-17s %d credits\n",c[ci].id,c[ci].name,c[ci].credits);
        total+=c[ci].credits;
    }
    printf("Total credits = %d\n",total);
}
int main(){
    int ch;
    do{
        printf("\n===== ELECTIVE COURSE REGISTRATION =====\n"
               "1.List courses  2.Register  3.Drop  4.My courses  5.Exit\nChoice: ");
        scanf("%d",&ch);
        switch(ch){
            case 1: listCourses(); break;
            case 2: registerStudent(); break;
            case 3: dropCourse(); break;
            case 4: printStudent(); break;
            case 5: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    }while(ch!=5);
    return 0;
}