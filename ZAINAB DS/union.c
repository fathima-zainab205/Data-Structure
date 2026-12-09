
#include<stdio.h>
#include<stdlib.h>

struct node
{
    int data;
    struct node*next;
    struct node*rep;
};

struct node*head[20];
int count=0;

void makeset(int x)
{
    struct node*n;

    if(findset(x)!=NULL)
    {
        printf("Element already exists");
        return;
    }

    if(count>=20)
    {
        printf("Maximum sets reached");
        return;
    }

    n=malloc(sizeof(struct node));

    if(n==NULL)
    {
        printf("Memory allocation failed");
        return;
    }

    n->data=x;
    n->next=NULL;
    n->rep=n;

    head[count++]=n;

    printf("Set created successfully");
}

struct node*findset(int x)
{
    int i;
    struct node*t;

    for(i=0;i<count;i++)
    {
        t=head[i];

        while(t!=NULL)
        {
            if(t->data==x)
                return t->rep;

            t=t->next;
        }
    }

    return NULL;
}

void unionset(int a,int b)
{
    struct node*s1,*s2,*t;

    s1=findset(a);
    s2=findset(b);

    if(s1==NULL || s2==NULL)
    {
        printf("Element not found");
        return;
    }

    if(s1==s2)
    {
        printf("Both belong to same set");
        return;
    }

    t=s2;

    while(t!=NULL)
    {
        t->rep=s1;
        t=t->next;
    }

    t=s1;

    while(t->next!=NULL)
        t=t->next;

    t->next=s2;

    printf("Union performed successfully");
}

void display(int x)
{
    struct node*r,*t;

    r=findset(x);

    if(r==NULL)
    {
        printf("Elements not found");
        return;
    }

    printf("\nSet members containing %d: ",x);

    for(t=r;t!=NULL;t=t->next)
        printf("%d ",t->data);
}

int main()
{
    int opt,a,b;

    do
    {
        printf("\n\n1.Makeset");
        printf("\n2.Findset");
        printf("\n3.Unionset");
        printf("\n4.Display");
        printf("\n5.Exit");

        printf("\nEnter your option:");
        scanf("%d",&opt);

        switch(opt)
        {
            case 1:
                printf("Enter the data:");
                scanf("%d",&a);
                makeset(a);
                break;

            case 2:
                printf("Enter set value:");
                scanf("%d",&a);

                if(findset(a)!=NULL)
                    printf("Set found representative = %d",
                           findset(a)->data);
                else
                    printf("Elements not found");
                break;

            case 3:
                printf("Enter first data:");
                scanf("%d",&a);

                printf("Enter second data:");
                scanf("%d",&b);

                unionset(a,b);
                break;

            case 4:
                printf("Enter the data:");
                scanf("%d",&a);
                display(a);
                break;

            case 5:
                printf("Exiting...");
                break;

            default:
                printf("Invalid option");
        }

    }while(opt!=5);

    return 0;
}

