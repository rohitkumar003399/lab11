#include<stdio.h>
#include<string.h>
typedef struct {
    char name[30]; int card; int cups; float spent; char member[30];
}loyaltycard;

void P_card(loyaltycard *a){
    printf("\n================\nBREW HAVEN LOYALTY CARD\n================\n\n");
    for(int i=0; i<2; i++){
        printf("Name: %s\n",a[i].name);
        printf("Card: %d\n",a[i].card);
        printf("Cups: %d\n",a[i].cups);
        printf("Spent money: %.2f\n\n",a[i].spent);
    }
}

void addcups(loyaltycard *a,int *cups,int *price){
    for(int i=0; i<2; i++){
        int bounce=0;
        if(cups[i]<0){cups[i]=0;}
        if(price[i]<0){price[i]=0;}
       a[i].cups += cups[i];
        a[i].spent += (cups[i] * price[i]);

        int bonus = 0;
        while (a[i].cups / 10 > bonus) {
            a[i].cups += 1;
            a[i].spent -= price[i];
            if (a[i].spent < 0.0f) {
                a[i].spent = 0.0f;
            }
            bonus++;
        }
    }
}

int main(){
    loyaltycard a[2];
    for(int i=0; i<2; i++){
        printf("For card %d\n",i+1);
        printf("Name: ");
        fgets(a[i].name,sizeof(a[i].name),stdin);
        a[i].name[strcspn(a[i].name,"\n")]='\0';
        printf("ID card: ");
        scanf("%d",&a[i].card);
        while(getchar() != '\n');
        printf("Cups: ");
        scanf("%d",&a[i].cups);
        while(getchar() != '\n');
        printf("Total Money spent: ");
        scanf("%f",&a[i].spent);
        while(getchar() != '\n');
        printf("Member: ");
        fgets(a[i].member,sizeof(a[i].member),stdin);
        a[i].member[strcspn(a[i].member,"\n")]='\0';
    }
    if(a[0].cups>a[1].cups){printf("%s has more cups\n",a[0].name);}
    else if(a[1].cups>a[0].cups){printf("%s has more cups\n",a[1].name);}
    else{printf("Both have same number of cups\n");}

    P_card(a);

    char tier[2][10];
    int avg_cups[2];
    for (int i = 0; i < 2; i++) {
        if (a[i].cups < 0) { a[i].cups = 0; }
        avg_cups[i] = (a[i].cups > 0) ? (a[i].spent / a[i].cups) : 0.0f;
        printf("Average per cup for %s: %.2f\n", a[i].name, avg_cups[i]);
    }

    for(int i=0; i<2; i++){
    switch (a[i].cups / 5) {
        case 0:
        case 1:
            strcpy(tier[i], "BRONZE");
            break;
        case 2:
        case 3:
        case 4:
            strcpy(tier[i], "SILVER");
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            strcpy(tier[i], "GOLD");
            break;
            default:
            strcpy(tier[i], "PLATINUM");
            break;
        }
    }
    int extracup[2];
    int price[2];
    for(int i=0; i<2; i++){
        printf("For card %d\n",i+1);
        printf("Extra_cups: ");
        scanf("%d",&extracup[i]);
        printf("Price: ");
        scanf("%d",&price[i]);
    }
    addcups(a,extracup,price);

    for (int i = 0; i < 2; i++) {
        switch (a[i].cups / 5) {
            case 0: 
            case 1: 
            strcpy(tier[i], "BRONZE"); 
            break;
            case 2: 
            case 3: 
            case 4: 
            strcpy(tier[i], "SILVER"); 
            break;
            case 5:
            case 6: 
            case 7: 
            case 8: 
            case 9: 
            strcpy(tier[i], "GOLD"); 
            break;
            default: 
            strcpy(tier[i], "PLATINUM"); 
            break;
        }
    }
    for(int i=0; i<2; i++){
        printf("Name: %s\n",a[i].name);
        printf("Card: %d\n",a[i].card);
        printf("Cups: %d\n",a[i].cups);
        printf("Spent money: %.2f\n\n",a[i].spent);
        printf("Tier : %s\n",tier[i]);
        printf("average per cups is %.2f\n",a[i].spent/a[i].cups);
    }
}