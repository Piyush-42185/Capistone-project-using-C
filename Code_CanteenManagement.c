#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NAME_LEN 40
#define LOW_STOCK_LIMIT 5
#define ITEMS_FILE "items.txt"
#define ORDERS_FILE "orders.txt"
#define SALES_FILE "sales_report.txt"

typedef enum { VEG=1, NON_VEG, SNACKS, BEVERAGES, DESSERTS } FoodCategory;
typedef enum { CASH=1, CARD, UPI } PaymentMode;

typedef struct {
    int code;
    char name[NAME_LEN];
    FoodCategory category;
    float price;
    int quantity;
} FoodItem;

typedef union {
    float cash;
    char card[20];
    char upi[50];
} PaymentDetails;

typedef struct {
    int orderId;
    float total;
    PaymentMode mode;
    PaymentDetails payment;
} Bill;

typedef struct {
    int orderId, itemCode, quantity;
    char itemName[NAME_LEN];
    float amount;
} OrderItem;

/* Function declarations */
int readInt(const char *);
float readFloat(const char *);
void readString(const char *, char *, int);
const char *categoryName(FoodCategory);
int findItem(const FoodItem *, int, int);
void addItem(FoodItem **, int *);
void displayMenu(const FoodItem *, int);
void searchItem(const FoodItem *, int);
void modifyItem(FoodItem *, int, int);
void deleteItem(FoodItem **, int *, int);
void displayLowStock(const FoodItem *, int);
void placeOrder(const FoodItem *, int);
int getCart(OrderItem **);
void clearCart(void);
void recordSale(OrderItem);
int getSalesHistory(OrderItem **);
void freeOrderData(void);
float calculateBill(const FoodItem *, int, int);
void updateStock(FoodItem *, int);
void recordPayment(Bill *);
void generateBill(FoodItem *, int, Bill **, int *);
int nextOrderId(void);
void setLastOrderId(int);
void displaySalesSummary(const Bill *, int);
void displayCanteenDashboard(const FoodItem *, int, const Bill *, int);
void saveItems(const FoodItem *, int);
void loadItems(FoodItem **, int *);
void appendOrder(const Bill *, const OrderItem *, int);
void loadOrders(Bill **, int *);
void writeSalesReport(const Bill *, int);
void saveAndLoadRecords(FoodItem **, int *, Bill *, int);

/* orders.c state */
static OrderItem *cart=NULL, *history=NULL;
static int cartCount=0, historyCount=0;

/* billing.c state */
static int transactionCounter=1000;

int readInt(const char *m) {
    char s[100], e;
    int x;
    while (1) {
        printf("%s", m);
        if (fgets(s, sizeof s, stdin) && sscanf(s, "%d %c", &x, &e)==1) return x;
        printf("Invalid input.\n");
    }
}

float readFloat(const char *m) {
    char s[100], e;
    float x;
    while (1) {
        printf("%s", m);
        if (fgets(s, sizeof s, stdin) && sscanf(s, "%f %c", &x, &e)==1) return x;
        printf("Invalid input.\n");
    }
}

void readString(const char *m, char *s, int z) {
    int i;
    do {
        printf("%s", m);
        fgets(s, z, stdin);
        s[strcspn(s, "\n")]=0;
    } while (!strlen(s));
    for (i=0; s[i]; i++) if (s[i]=='|') s[i]='/';
}

const char *categoryName(FoodCategory c) {
    static const char *n[]={"Unknown","Veg","Non-Veg","Snacks","Beverages","Desserts"};
    return c>=VEG && c<=DESSERTS ? n[c] : n[0];
}

int findItem(const FoodItem *a, int n, int code) {
    int i;
    for (i=0; i<n; i++) if (a[i].code==code) return i;
    return -1;
}

void addItem(FoodItem **a, int *n) {
    FoodItem x, *t;
    int c;
    do {
        x.code=readInt("Item code: ");
        if (x.code<=0) printf("Code must be positive.\n");
        else if (findItem(*a,*n,x.code)>=0) {
            printf("Code already exists.\n");
            x.code=-1;
        }
    } while (x.code<=0);
    readString("Item name: ",x.name,NAME_LEN);
    do { c=readInt("Category (1-Veg 2-NonVeg 3-Snacks 4-Beverages 5-Desserts): "); } while(c<1||c>5);
    x.category=(FoodCategory)c;
    do { x.price=readFloat("Price: "); } while(x.price<0);
    do { x.quantity=readInt("Quantity: "); } while(x.quantity<0);
    t=realloc(*a,(*n+1)*sizeof **a);
    if(!t) { printf("Memory allocation failed.\n"); return; }
    *a=t;
    (*a)[(*n)++]=x;
    printf("Item added successfully.\n");
}

void displayMenu(const FoodItem *a, int n) {
    int i;
    if(!n) { printf("Menu is empty.\n"); return; }
    printf("\n%-6s %-20s %-12s %-10s %-8s\n","Code","Name","Category","Price","Stock");
    for(i=0;i<n;i++) {
        printf("%-6d %-20s %-12s Rs.%-7.2f ",a[i].code,a[i].name,categoryName(a[i].category),a[i].price);
        if(a[i].quantity) printf("%d\n",a[i].quantity);
        else printf("OUT\n");
    }
}

void searchItem(const FoodItem *a,int n) {
    int ch,code,i,f=0;
    char s[NAME_LEN];
    if(!n) { printf("Menu is empty.\n"); return; }
    ch=readInt("1. Search by code\n2. Search by name\nChoice: ");
    if(ch==1) {
        code=readInt("Code: ");
        i=findItem(a,n,code);
        if(i<0) { printf("Item not found.\n"); return; }
        printf("%d | %s | %s | Rs.%.2f | Stock %d\n",a[i].code,a[i].name,categoryName(a[i].category),a[i].price,a[i].quantity);
    } else if(ch==2) {
        readString("Name: ",s,NAME_LEN);
        for(i=0;i<n;i++) if(strstr(a[i].name,s)) {
            printf("%d | %s | Rs.%.2f | %d\n",a[i].code,a[i].name,a[i].price,a[i].quantity);
            f=1;
        }
        if(!f) printf("Item not found.\n");
    } else printf("Invalid choice.\n");
}

void modifyItem(FoodItem *a,int n,int code) {
    int i=findItem(a,n,code),ch,c;
    if(i<0) { printf("Item not found.\n"); return; }
    printf("1.Name 2.Category 3.Price 4.Quantity 5.All\n");
    ch=readInt("Choice: ");
    if(ch<1||ch>5) { printf("Invalid choice.\n"); return; }
    if(ch==1||ch==5) readString("New name: ",a[i].name,NAME_LEN);
    if(ch==2||ch==5) {
        do { c=readInt("Category (1-5): "); } while(c<1||c>5);
        a[i].category=(FoodCategory)c;
    }
    if(ch==3||ch==5) do { a[i].price=readFloat("New price: "); } while(a[i].price<0);
    if(ch==4||ch==5) do { a[i].quantity=readInt("New quantity: "); } while(a[i].quantity<0);
    printf("Item modified.\n");
}

void deleteItem(FoodItem **a,int *n,int code) {
    int i=findItem(*a,*n,code);
    FoodItem *t;
    if(i<0) { printf("Item not found.\n"); return; }
    for(;i<*n-1;i++) (*a)[i]=(*a)[i+1];
    (*n)--;
    if(!*n) { free(*a); *a=NULL; }
    else if((t=realloc(*a,*n*sizeof **a))) *a=t;
    printf("Item deleted.\n");
}

void displayLowStock(const FoodItem *a,int n) {
    int i,f=0;
    printf("\n--- LOW STOCK ---\n");
    for(i=0;i<n;i++) if(a[i].quantity<=LOW_STOCK_LIMIT) {
        printf("%d | %s | Stock: %d\n",a[i].code,a[i].name,a[i].quantity);
        f=1;
    }
    if(!f) printf("No low-stock items.\n");
}

void placeOrder(const FoodItem *a,int n) {
    int code,q,i,k,ci,used;
    OrderItem *t;
    if(!n) { printf("Menu is empty.\n"); return; }
    while(1) {
        displayMenu(a,n);
        code=readInt("Item code (0 to finish): ");
        if(!code) break;
        k=findItem(a,n,code);
        if(k<0) { printf("Item not found.\n"); continue; }
        q=readInt("Quantity: ");
        if(q<=0) { printf("Invalid quantity.\n"); continue; }
        used=0; ci=-1;
        for(i=0;i<cartCount;i++) if(cart[i].itemCode==code) {
            used+=cart[i].quantity; ci=i;
        }
        if(used+q>a[k].quantity) {
            printf("Insufficient stock. Available: %d\n",a[k].quantity-used);
            continue;
        }
        if(ci>=0) {
            cart[ci].quantity+=q;
            cart[ci].amount=cart[ci].quantity*a[k].price;
        } else {
            t=realloc(cart,(cartCount+1)*sizeof *cart);
            if(!t) { printf("Memory error.\n"); return; }
            cart=t;
            cart[cartCount].orderId=0;
            cart[cartCount].itemCode=code;
            strcpy(cart[cartCount].itemName,a[k].name);
            cart[cartCount].quantity=q;
            cart[cartCount].amount=q*a[k].price;
            cartCount++;
        }
        printf("Added to order.\n");
    }
    if(cartCount) printf("Order ready. Generate bill using option 7.\n");
}

int getCart(OrderItem **p) { *p=cart; return cartCount; }

void clearCart(void) {
    free(cart); cart=NULL; cartCount=0;
}

void recordSale(OrderItem x) {
    OrderItem *t=realloc(history,(historyCount+1)*sizeof *history);
    if(t) { history=t; history[historyCount++]=x; }
}

int getSalesHistory(OrderItem **p) { *p=history; return historyCount; }

void freeOrderData(void) {
    free(cart); free(history);
    cart=history=NULL; cartCount=historyCount=0;
}

int nextOrderId(void) { return ++transactionCounter; }

void setLastOrderId(int id) {
    if(id>transactionCounter) transactionCounter=id;
}

float calculateBill(const FoodItem *x,int code,int q) {
    return x&&x->code==code ? x->price*q : 0;
}

void updateStock(FoodItem *x,int q) {
    if(x&&q>0&&q<=x->quantity) x->quantity-=q;
}

void recordPayment(Bill *b) {
    int i,ok;
    char s[50];
    do { b->mode=(PaymentMode)readInt("Payment: 1.Cash 2.Card 3.UPI: "); }
    while(b->mode<CASH||b->mode>UPI);
    if(b->mode==CASH) {
        do { b->payment.cash=readFloat("Cash received: Rs."); } while(b->payment.cash<b->total);
        printf("Change: Rs.%.2f\n",b->payment.cash-b->total);
    } else if(b->mode==CARD) {
        do {
            readString("Card number (12-19 digits): ",s,sizeof s);
            ok=strlen(s)>=12&&strlen(s)<=19;
            for(i=0;s[i]&&ok;i++) if(s[i]<'0'||s[i]>'9') ok=0;
            if(!ok) printf("Invalid card.\n");
        } while(!ok);
        snprintf(b->payment.card,sizeof b->payment.card,"****%s",s+strlen(s)-4);
    } else {
        do {
            readString("UPI ID: ",s,sizeof s);
            if(!strchr(s,'@')) printf("Invalid UPI ID.\n");
        } while(!strchr(s,'@'));
        strcpy(b->payment.upi,s);
    }
}

void generateBill(FoodItem *a,int n,Bill **bills,int *nb) {
    OrderItem *cartp,*v=NULL;
    Bill b,*tb;
    int nc,k,nv=0;
    register int i;
    nc=getCart(&cartp);
    if(!nc) { printf("Place an order first.\n"); return; }
    b.orderId=nextOrderId(); b.total=0;
    printf("\n========== BILL #%d ==========\n",b.orderId);
    for(i=0;i<nc;i++) {
        k=findItem(a,n,cartp[i].itemCode);
        if(k<0||cartp[i].quantity>a[k].quantity) {
            printf("%s skipped - unavailable stock.\n",cartp[i].itemName);
            continue;
        }
        cartp[i].orderId=b.orderId;
        cartp[i].amount=calculateBill(&a[k],cartp[i].itemCode,cartp[i].quantity);
        {
            OrderItem *tmp=realloc(v,(nv+1)*sizeof *v);
            if(!tmp) { free(v); printf("Memory error.\n"); return; }
            v=tmp;
        }
        v[nv++]=cartp[i];
        b.total+=cartp[i].amount;
        printf("%-20s x%d = Rs.%.2f\n",cartp[i].itemName,cartp[i].quantity,cartp[i].amount);
    }
    if(!nv) { printf("No valid items to bill.\n"); free(v); clearCart(); return; }
    printf("TOTAL = Rs.%.2f\n",b.total);
    recordPayment(&b);
    for(i=0;i<nv;i++) {
        k=findItem(a,n,v[i].itemCode);
        if(k>=0) updateStock(&a[k],v[i].quantity);
        recordSale(v[i]);
    }
    tb=realloc(*bills,(*nb+1)*sizeof **bills);
    if(!tb) { free(v); printf("Unable to store bill.\n"); return; }
    *bills=tb; (*bills)[(*nb)++]=b;
    appendOrder(&b,v,nv);
    saveItems(a,n);
    free(v); clearCart();
    printf("Bill generated successfully.\n");
}

void displaySalesSummary(const Bill *b,int n) {
    int i,c=0,d=0,u=0;
    float s=0;
    if(!n) { printf("No sales recorded.\n"); return; }
    for(i=0;i<n;i++) {
        s+=b[i].total;
        if(b[i].mode==CASH)c++;
        else if(b[i].mode==CARD)d++;
        else u++;
    }
    printf("\n===== SALES SUMMARY =====\nTotal Orders : %d\nTotal Sales : Rs.%.2f\nAverage Bill : Rs.%.2f\nCash: %d | Card: %d | UPI: %d\n",n,s,s/n,c,d,u);
}

void displayCanteenDashboard(const FoodItem *a,int n,const Bill *b,int nb) {
    int i,j,stock=0,low=0,out=0,q,max=0,nh;
    float sales=0;
    char popular[NAME_LEN]="None";
    OrderItem *h;
    for(i=0;i<n;i++) {
        stock+=a[i].quantity;
        if(!a[i].quantity) out++;
        else if(a[i].quantity<=LOW_STOCK_LIMIT) low++;
    }
    for(i=0;i<nb;i++) sales+=b[i].total;
    nh=getSalesHistory(&h);
    for(i=0;i<nh;i++) {
        q=0;
        for(j=0;j<nh;j++) if(h[i].itemCode==h[j].itemCode) q+=h[j].quantity;
        if(q>max) { max=q; strcpy(popular,h[i].itemName); }
    }
    printf("\n===== CANTEEN DASHBOARD =====\nMenu Items   : %d\nTotal Stock  : %d\nLow Stock    : %d\nOut of Stock : %d\nTotal Orders : %d\nTotal Sales  : Rs.%.2f\nMost Ordered : %s",n,stock,low,out,nb,sales,popular);
    if(max) printf(" (%d units)",max);
    printf("\n");
}

void saveItems(const FoodItem *a,int n) {
    FILE *f=fopen(ITEMS_FILE,"w");
    int i;
    if(!f) { printf("Cannot save items.\n"); return; }
    for(i=0;i<n;i++) fprintf(f,"%d|%s|%d|%.2f|%d\n",a[i].code,a[i].name,a[i].category,a[i].price,a[i].quantity);
    fclose(f);
}

void loadItems(FoodItem **a,int *n) {
    FILE *f=fopen(ITEMS_FILE,"r");
    FoodItem x,*t;
    char line[150];
    int c;
    if(!f) return;
    while(fgets(line,sizeof line,f)) {
        if(sscanf(line,"%d|%39[^|]|%d|%f|%d",&x.code,x.name,&c,&x.price,&x.quantity)!=5) continue;
        if(x.code<=0||x.price<0||x.quantity<0||c<1||c>5||findItem(*a,*n,x.code)>=0) continue;
        x.category=(FoodCategory)c;
        t=realloc(*a,(*n+1)*sizeof **a);
        if(!t) break;
        *a=t; (*a)[(*n)++]=x;
    }
    fclose(f);
}

void appendOrder(const Bill *b,const OrderItem *x,int n) {
    FILE *f=fopen(ORDERS_FILE,"a");
    int i;
    char d[50];
    if(!f) return;
    if(b->mode==CASH) snprintf(d,sizeof d,"%.2f",b->payment.cash);
    else if(b->mode==CARD) strcpy(d,b->payment.card);
    else strcpy(d,b->payment.upi);
    fprintf(f,"B|%d|%.2f|%d|%s\n",b->orderId,b->total,b->mode,d);
    for(i=0;i<n;i++) fprintf(f,"I|%d|%d|%d|%.2f|%s\n",x[i].orderId,x[i].itemCode,x[i].quantity,x[i].amount,x[i].itemName);
    fclose(f);
}

void loadOrders(Bill **b,int *n) {
    FILE *f=fopen(ORDERS_FILE,"r");
    char line[200],d[50];
    Bill x,*t;
    OrderItem it;
    int m;
    if(!f) return;
    while(fgets(line,sizeof line,f)) {
        if(line[0]=='B'&&sscanf(line,"B|%d|%f|%d|%49[^\n]",&x.orderId,&x.total,&m,d)==4) {
            x.mode=(PaymentMode)m;
            if(x.mode==CASH) x.payment.cash=(float)atof(d);
            else if(x.mode==CARD) strcpy(x.payment.card,d);
            else strcpy(x.payment.upi,d);
            t=realloc(*b,(*n+1)*sizeof **b);
            if(!t) break;
            *b=t; (*b)[(*n)++]=x;
            setLastOrderId(x.orderId);
        } else if(line[0]=='I'&&sscanf(line,"I|%d|%d|%d|%f|%39[^\n]",&it.orderId,&it.itemCode,&it.quantity,&it.amount,it.itemName)==5)
            recordSale(it);
    }
    fclose(f);
}

void writeSalesReport(const Bill *b,int n) {
    FILE *f=fopen(SALES_FILE,"w");
    time_t now=time(NULL);
    struct tm *t=localtime(&now);
    float total=0;
    int i;
    if(!f) { printf("Cannot create report.\n"); return; }
    fprintf(f,"CAMPUS CANTEEN SALES REPORT\nDate: %02d/%02d/%04d\n\n",t->tm_mday,t->tm_mon+1,t->tm_year+1900);
    for(i=0;i<n;i++) {
        fprintf(f,"Order %d | Rs.%.2f | %s\n",b[i].orderId,b[i].total,b[i].mode==CASH?"Cash":b[i].mode==CARD?"Card":"UPI");
        total+=b[i].total;
    }
    fprintf(f,"\nTotal Orders: %d\nTotal Sales: Rs.%.2f\n",n,total);
    fclose(f);
    printf("Sales report created.\n");
}

void saveAndLoadRecords(FoodItem **a,int *n,Bill *b,int nb) {
    int ch=readInt("1.Save Items\n2.Reload Items\n3.Write Sales Report\nChoice: ");
    if(ch==1) { saveItems(*a,*n); printf("Items saved.\n"); }
    else if(ch==2) {
        free(*a); *a=NULL; *n=0;
        loadItems(a,n);
        printf("Items reloaded.\n");
    }
    else if(ch==3) writeSalesReport(b,nb);
    else printf("Invalid choice.\n");
}

int main(void) {
    FoodItem *items=NULL;
    Bill *bills=NULL;
    int ni=0,nb=0,ch,code;
    loadItems(&items,&ni);
    loadOrders(&bills,&nb);
    do {
        printf("\n===== CAMPUS CANTEEN MANAGEMENT SYSTEM =====\n"
               "1. Add Food Item\n2. Display Menu\n3. Search Item\n4. Modify Item\n"
               "5. Delete Item\n6. Place Order\n7. Generate Bill\n8. Display Low Stock\n"
               "9. Sales Summary\n10. Dashboard\n11. Save/Load Records\n12. Exit\n");
        ch=readInt("Enter choice: ");
        switch(ch) {
            case 1:addItem(&items,&ni);break;
            case 2:displayMenu(items,ni);break;
            case 3:searchItem(items,ni);break;
            case 4:code=readInt("Enter item code: ");modifyItem(items,ni,code);break;
            case 5:code=readInt("Enter item code: ");deleteItem(&items,&ni,code);break;
            case 6:placeOrder(items,ni);break;
            case 7:generateBill(items,ni,&bills,&nb);break;
            case 8:displayLowStock(items,ni);break;
            case 9:displaySalesSummary(bills,nb);break;
            case 10:displayCanteenDashboard(items,ni,bills,nb);break;
            case 11:saveAndLoadRecords(&items,&ni,bills,nb);break;
            case 12:saveItems(items,ni);printf("Records saved. Goodbye!\n");break;
            default:printf("Invalid choice.\n");
        }
    } while(ch!=12);
    free(items);
    free(bills);
    freeOrderData();
    return 0;
}
