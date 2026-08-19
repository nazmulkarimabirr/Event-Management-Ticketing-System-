// ------ (1) HEADER & CONSTANTS ------
// 1.1 Standard Libraries
#include<stdio.h> 
#include<string.h> 
#include<stdlib.h> 
#include<ctype.h>
#include<time.h>


// 1.2 Constants/Limits Definition
#define MAX_USERS 100
#define MAX_EVENTS 50
#define MAX_BOOKINGS 100


// 1.3 Console Formatting
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"
#define ITALIC  "\033[3m"
#define RESET   "\033[0m"



// ------ (2) DATA STRUCTURES ------
// 2.1 User Structure
typedef struct {
    char username[50];
    char password[50];
    char role[10];
} User;


// 2.2 Event Structure
typedef struct {
    int id;
    char name[100];
    char date[11]; 
    char venue[100];
    int totalVIPSeats;
    int totalRegularSeats;
    int totalStudentSeats;
    int availableVIPSeats;
    int availableRegularSeats;
    int availableStudentSeats;
    float priceVIP;
    float priceRegular;
    float priceStudent;
    char category[50];
    float discount;
    int soldVIP;
    int soldRegular;
    int soldStudent;
    char discountNote[50];
} Event;


// 2.3 Booking Structure
typedef struct {
    int bookingID;
    int eventID;
    char customerName[50];
    char customerPhone[15];
    char customerEmail[50];
    char bookedBy[50]; 
    int vipTickets;
    int regularTickets;
    int studentTickets;
    float totalAmount;
    char bookingDate[11];      
    char bookingTime[9];       
    char paymentMethod[30];
    char discountCode[20];
    float discountAmount;
} Booking;



// ----- (3) Global Variable -----
// 3.1 Global Data Arrays
User users[MAX_USERS];
Event events[MAX_EVENTS];
Booking bookings[MAX_BOOKINGS];


// 3.2 Global Counters
int userCount = 0;
int eventCount = 0;
int bookingCount = 0;


// 3.3 File Name Constants
const char *USER_FILE = "user_credentials.txt";
const char *EVENT_FILE = "event_database.txt";
const char *BOOKING_FILE = "event_bookings.txt";




// ------ (4) FUNCTION DECLARATIONS ------
void userMenu(int userIndex);
void loadUsers();
void saveUsers();
void loadEvents();
void saveEvents();
void loadBookings();
void saveBookings();



// ------ (5) UTILITY FUNCTIONS ------
// --- 5.1 Date & Time Utilities ---
// 5.1.1 getCurrentDate() --- (Get current date)
void getCurrentDate(char *date) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(date, 11, "%d/%m/%Y", tm_info);
}


// 5.1.2 getCurrentTime() --- (Get current time) 
void getCurrentTime(char *timeStr) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(timeStr, 9, "%H:%M:%S", tm_info);
}


// 5.1.3 getCurrentDateTime() --- (Get current date & time)
void getCurrentDateTime(char *datetime) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(datetime, 20, "%d/%m/%Y %H:%M:%S", tm_info);
}


// --- 5.2 String Utilities ---
// 5.2.1 toLowerCase() --- (Convert string to lowercase)
void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++){
        str[i] = tolower((unsigned char)str[i]);
    } 
}



// --- 5.3 User Interface Utilities ---
// 5.3.1 pressEnter() --- (Pause and wait for Enter)
void pressEnter(const char *context){
    if (context != NULL) {
        if (strcmp(context, "user") == 0){
            printf(RED"Press Enter to go to your USER DASHBOARD -> "RESET);
        }
        else if (strcmp(context, "manager") == 0) {
            printf(RED"Press Enter to go to your Manager Dashboard -> "RESET);
        }
        else if (strcmp(context, "tryAgain") == 0) {
            printf(RED"Press Enter to Try Again -> "RESET);
        } 
        else if (strcmp(context, "tryDifferent") == 0) {
            printf(RED"Press Enter to Try Different USER Name -> "RESET);
        }
        else if (strcmp(context, "dashboard") == 0) {
            printf(RED"Press Enter to go to your Dashboard -> "RESET);
        }
        else{ 
            printf("Press Enter to continue -> ");
        }
    }
    else{
        printf("Press Enter to continue -> ");
    }
    while(getchar() != '\n');
}


// 5.3.2 printRole() ---- (Print role in capital letters)
char* printRole(char *role) {

    if (strcmp(role, "manager") == 0) return "MANAGER";
    else if (strcmp(role, "user") == 0) return "USER";

    return role;

}


// --- 5.4 Input Validation Utilities ---
// 5.4.1 getInteger() --- (Get validated integer input)
int getInteger(int min, int max) {

    int x;
    while (scanf("%d", &x) != 1 || x < min || x > max){
        printf("Please enter a valid number between(%d-%d): ", min, max);
        while(getchar() != '\n');
    }

    return x;
}


// 5.4.2 getFloat() --- (Get validated float input)
float getFloat() {
    float x;
    while (scanf("%f", &x) != 1){
        printf("Enter a vaid number: ");
        while (getchar() != '\n');
    }
    return x;
}


// --- 5.5 Search & Lookup Utilities ---
// 5.5.1 findEventIndexByID() --- (Find event by ID)
int findEventIndexByID(int id) {
    for(int i = 0; i<eventCount; i++){
        if (events[i].id == id){
            return i;
        } 
    }
    return -1;
}


// 5.5.2 getNextEventID() --- (Generate next event ID)
int getNextEventID() {
    int max = 0;
    for(int i=0; i<eventCount; i++) {
        if (events[i].id > max ) {
            max = events[i].id;
        }
    }
    return max+1;
}


// 5.5.3 findBookingIndex() --- (Find booking by ID)
int findBookingIndex(int bookingID) {
    for(int i = 0; i < bookingCount; i++) {
        if(bookings[i].bookingID == bookingID) return i;
    }
    return -1;
}


// 5.5.4 getNextBookingID() --- (Generate next booking ID)
int getNextBookingID() {
    int max = 0;
    for(int i = 0; i < bookingCount; i++) {
        if(bookings[i].bookingID > max) max = bookings[i].bookingID;
    }
    return max + 1;
}


// 5.5.5 validateDiscountCode() ---- (Validate discount code)
int validateDiscountCode(int eventIdx, const char *code) {
    if(strlen(code) == 0) return 0;
    Event e = events[eventIdx];
    if(e.discount <= 0) return 0;
    if(strlen(e.discountNote) == 0 || strcmp(e.discountNote, "N/A") == 0) {
        return 0;
    }
    char eventCode[50], inputCode[50];
    strcpy(eventCode, e.discountNote);
    strcpy(inputCode, code);
    toLowerCase(eventCode);
    toLowerCase(inputCode);
    if(strcmp(eventCode, inputCode) == 0) {
        return 1;
    }
    return 0;
}





// ----- (6) FILE OPERATIONS ------
// --- 6.1 User File Operations ---
// 6.1.1 saveUsers() --- (Save users to file)
void saveUsers() {
    FILE *fp = fopen(USER_FILE, "w");
    if(!fp){
        printf("Error -> Failed to save user data.\n");
        return;
    }
    for (int i = 0; i < userCount; i++){
        fprintf(fp, "%s,%s,%s\n", users[i].username, users[i].password, users[i].role);
    }
    fclose(fp);
}



// 6.1.2 loadUsers() --- (Load users from file)
void loadUsers() {
    FILE *fp = fopen(USER_FILE, "r");
    if(!fp) {
        strcpy(users[userCount].username, "Abir");
        strcpy(users[userCount].password, "Abir7");
        strcpy(users[userCount].role, "manager");
        userCount++;
        saveUsers();
        return;
    }
    char line[200];
    userCount = 0;
    while(fgets(line, sizeof(line), fp)){
        line[strcspn(line, "\n")]='\0';
        if(strlen(line) == 0) continue;
        char *p = strtok(line, ",");
        if(!p) continue;
        strcpy(users[userCount].username, p);
        p = strtok(NULL, ",");
        if(!p) continue;
        strcpy(users[userCount].password, p);
        p = strtok(NULL, ",");
        if(!p) continue;
        strcpy(users[userCount].role, p);
        userCount++;
    }
    fclose(fp);
}



// --- 6.2 Event File Operations ---
// 6.2.1 saveEvents() --- (Save events to file)
void saveEvents() {
    FILE *fp = fopen(EVENT_FILE, "w");
    if(!fp) {
        printf("Error opening file to save event.\n");
        return;
    }
    for (int i = 0; i < eventCount; i++) {
        Event e = events[i];

        fprintf(fp, "%d|%s|%s|%s|%d|%d|%d|%d|%d|%d|%.2f|%.2f|%.2f|%s|%.2f|%d|%d|%d|%s\n",
                e.id,
                e.name,
                e.date,
                e.venue,
                e.totalVIPSeats,
                e.totalRegularSeats,
                e.totalStudentSeats,
                e.availableVIPSeats,
                e.availableRegularSeats,
                e.availableStudentSeats,
                e.priceVIP,
                e.priceRegular,
                e.priceStudent,
                e.category,
                e.discount,
                e.soldVIP,
                e.soldRegular,
                e.soldStudent,
                e.discountNote);
    }
    fclose(fp);
}



// 6.2.2 loadEvents() --- (Load events from file)
void loadEvents() {
    FILE *fp = fopen(EVENT_FILE, "r");
    if (!fp) return;

    eventCount = 0;

    while (1) {
        Event e;

        int fields = fscanf(fp,
            "%d|%99[^|]|%10[^|]|%99[^|]|%d|%d|%d|%d|%d|%d|%f|%f|%f|%49[^|]|%f|%d|%d|%d|%49[^\n]\n",
            &e.id,
            e.name,
            e.date,
            e.venue,
            &e.totalVIPSeats,
            &e.totalRegularSeats,
            &e.totalStudentSeats,
            &e.availableVIPSeats,
            &e.availableRegularSeats,
            &e.availableStudentSeats,
            &e.priceVIP,
            &e.priceRegular,
            &e.priceStudent,
            e.category,
            &e.discount,
            &e.soldVIP,
            &e.soldRegular,
            &e.soldStudent,
            e.discountNote
        );

        if (fields != 19) break;

        if (strlen(e.discountNote) == 0)
            strcpy(e.discountNote, "N/A");

        events[eventCount++] = e;

        if (eventCount >= MAX_EVENTS) break;
    }

    fclose(fp);
}



// --- 6.3 Booking File Operations ---
// 6.3.1 saveBookings() --- save bookings to file
void saveBookings() {
    FILE *fp = fopen(BOOKING_FILE, "w");
    if(!fp) {
        printf("Error saving bookings.\n");
        return;
    }
    for(int i = 0; i < bookingCount; i++) {
        Booking b = bookings[i];
        fprintf(fp, "%d|%d|%s|%s|%s|%s|%d|%d|%d|%.2f|%s|%s|%s|%s|%.2f\n",
            b.bookingID, b.eventID, b.customerName, b.customerPhone,
            b.customerEmail, b.bookedBy, b.vipTickets, b.regularTickets, 
            b.studentTickets, b.totalAmount, b.bookingDate,
            b.bookingTime, b.paymentMethod, b.discountCode, b.discountAmount);
    }
    fclose(fp);
}

// 6.3.2 loadBookings() --- (Load bookings from file)
void loadBookings() {
    FILE *fp = fopen(BOOKING_FILE, "r");
    if(!fp) return;
    
    bookingCount = 0;
    while(bookingCount < MAX_BOOKINGS) {
        Booking b;
        int fields = fscanf(fp, "%d|%d|%49[^|]|%14[^|]|%49[^|]|%49[^|]|%d|%d|%d|%f|%10[^|]|%8[^|]|%29[^|]|%19[^|]|%f\n",
            &b.bookingID, &b.eventID, b.customerName, b.customerPhone,
            b.customerEmail, b.bookedBy, &b.vipTickets, &b.regularTickets,
            &b.studentTickets, &b.totalAmount, b.bookingDate,
            b.bookingTime, b.paymentMethod, b.discountCode, &b.discountAmount);
        
        if(fields != 15) break;  
        bookings[bookingCount++] = b;
    }
    fclose(fp);
}




// ----- (7) USER PROFILE MANAGEMENT -----
// 7.1 editProfile() --- (Edit username/password)
// manager case-13 / user case-9
void editProfile(int userIndex) {
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("                                         Edit My Profile\n");
    printf("----------------------------------------------------------------------------------------------------------\n\n");
    
    printf("Current Username: %s\n", users[userIndex].username);
    printf("Current Role: %s\n\n", printRole(users[userIndex].role));
    
    printf("  (1) Change Username\n");
    printf("  (2) Change Password\n");
    printf("  (3) Cancel\n\n");
    
    printf("Enter your choice: ");
    int choice = getInteger(1, 3);
    
    if(choice == 1) {
        char newUsername[50];
        getchar();
        printf("Enter new username: ");
        fgets(newUsername, sizeof(newUsername), stdin);
        newUsername[strcspn(newUsername, "\n")] = '\0';
        
        int exists = 0;
        for(int i = 0; i < userCount; i++) {
            if(i != userIndex && strcmp(users[i].username, newUsername) == 0) {
                exists = 1;
                break;
            }
        }
        
        if(exists) {
            printf("Username already taken.\n");
        } else {
            strcpy(users[userIndex].username, newUsername);
            saveUsers();
            printf("✓ Username updated successfully!\n");
        }
    }
    else if(choice == 2) {
        char newPassword[50];
        getchar();
        printf("Enter new password: ");
        fgets(newPassword, sizeof(newPassword), stdin);
        newPassword[strcspn(newPassword, "\n")] = '\0';
        
        strcpy(users[userIndex].password, newPassword);
        saveUsers();
        printf("✓ Password updated successfully!\n");
    }
    
    getchar();
    pressEnter("dashboard");
}




// user case-8 getTicket
void getTicket(const char *username) {  

    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("                                            GET TICKET RECEIPT\n");
    printf("----------------------------------------------------------------------------------------------------------\n\n");

    // Step 1: Count how many bookings this user has
    int userBookingCount = 0;
    for(int i = 0; i<bookingCount; i++) {
        if(strcmp(bookings[i].bookedBy, username) == 0) {
            userBookingCount++;
        }
    }

    // Handle case: user has no bookings
    if(userBookingCount == 0) {
        printf("You currently have no bookings to generate receipts for.\n");
        getchar();
        pressEnter("dashboard");
        return;
    }

    // Step 2: Display all user's bookings in a list
    printf("You have %d booking(s):\n", userBookingCount);
    printf("==========================================================================================================\n");
    printf("  %-8s %-20s %-45s %-9s\n", "ID", "Customer", "Event", "Amount (TK)");
    printf("----------------------------------------------------------------------------------------------------------\n");

    int displayCount = 0;
    for(int i = 0; i<bookingCount; i++){
        if(strcmp(bookings[i].bookedBy, username) == 0) {
            Booking *b = &bookings[i];
            int eventIdx = findEventIndexByID(b->eventID);
            displayCount++;

            if(eventIdx != -1) {
                char eventName[100];
                strncpy(eventName, events[eventIdx].name, sizeof(eventName)-1);
                printf("  %-8d %-20s %-45s %9.2f\n", b->bookingID, b->customerName,eventName,b->totalAmount);
            }
        }
    }
    printf("==========================================================================================================\n\n");

    // Step 3: Get booking ID from user (with cancel option)
    printf("Enter the Booking ID to generate the receipt (0 to cancel): ");
    int bookingID = getInteger(0, 100);
    if(bookingID == 0) {
        printf("\nCancelled. Returning to dashboard...\n");
        getchar();
        pressEnter("dashboard");
        return;
    }

    // Step 4: Validate the booking ID
    int bookingIdx = findBookingIndex(bookingID);
    if(bookingIdx == -1) {
        printf("\nNo booking found with ID %d.\n", bookingID);
        getchar();
        pressEnter("tryAgain");
        return;
    }

    
    // Step 5: Verify user owns this booking (security check)
    Booking *b = &bookings[bookingIdx];
    if(strcmp(b->bookedBy, username) != 0) {
        printf("\nAccess Denied: You can only view receipts for your own bookings.\n");
        printf("    This booking belongs to: %s\n", b->bookedBy);
        getchar();
        pressEnter("dashboard");
        return;
    }

    int eventIdx = findEventIndexByID(b->eventID);
    if(eventIdx == -1) {
        printf("\nEvent not found.\n");
        getchar();
        pressEnter("dashboard");
        return;
    }

    Event *e = &events[eventIdx];
    char currentDateTime[20];
    getCurrentDateTime(currentDateTime);


    // Step 6: Display full receipt on screen
    system("clear");
    printf("\n\n");

    printf("==========================================================================================================\n");
    printf("                                Event Management & Ticketing System                                  \n");
    printf("                                      By Nazmul Karim Abir                                        \n");
    printf("                                         TICKET RECEIPT                                              \n");
    printf("==========================================================================================================\n");

    // Booking info section
    printf("  Receipt No       : TICKET-%d\n", b->bookingID);
    printf("  Receipt Date     : %s\n", currentDateTime);
    printf("  Booking ID       : %d\n", b->bookingID);
    printf("  Booking Date     : %s\n", b->bookingDate);
    printf("  Payment Method   : %s\n", b->paymentMethod);
    printf("  Payment Status   : PAID\n");

    printf("\n                        Thank you for choosing our Event Management System!\n");
    printf("                     Download the receipt for more detailed information and records.\n");
    printf("                          For support, contact: nazmulkarimabir2004@gmail.com\n");
    printf("==========================================================================================================\n\n");


    // Step 7: Ask if user wants to save receipt to file
    printf("Do you want to save this receipt to a file?\n");
    printf("  (1) Yes\n");
    printf("  (2) No\n");
    printf("\nEnter your choice: ");
    int saveChoice = getInteger(1, 2);

    if(saveChoice == 1) {
        time_t t = time(NULL);          
        struct tm *tm_info = localtime(&t);    
        char timestamp[20];     //YYYYMMDD_HHMMSS
        strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", tm_info); 
        
        char filename[200];
        sprintf(filename, "%s-%d.txt", b->customerName, b->bookingID);

        FILE *fp = fopen(filename, "w");
        // Write receipt content to file (same format as screen display)
        fprintf(fp,"==========================================================================================================\n");
        fprintf(fp,"                                Event Management & Ticketing System                                  \n");
        fprintf(fp,"                                      By Nazmul Karim Abir                                        \n");
        fprintf(fp,"                                         TICKET RECEIPT                                              \n");
        fprintf(fp,"==========================================================================================================\n\n");

        fprintf(fp,"  (1)  Receipt No       : TICKET-%d\n", b->bookingID);
        fprintf(fp,"  (2)  Receipt Date     : %s\n", currentDateTime);
        fprintf(fp,"  (3)  Booking ID       : %d\n", b->bookingID);
        fprintf(fp,"  (4)  Booking Date     : %s\n", b->bookingDate);
        fprintf(fp,"  (5)  Payment Method   : %s\n", b->paymentMethod);
        fprintf(fp,"  (6)  Payment Status   : PAID\n");

        fprintf(fp, "\n----------------------------------------------------------------------------------------------------------\n");
        fprintf(fp, "                                      CUSTOMER INFORMATION\n");
        fprintf(fp, "----------------------------------------------------------------------------------------------------------\n");
        // Write customer info
        fprintf(fp, "  (7)  Name             : %s\n", b->customerName);
        fprintf(fp, "  (8)  Phone            : %s\n", b->customerPhone);
        fprintf(fp, "  (9)  Email            : %s\n", b->customerEmail);
        fprintf(fp, "  (10) Customer ID      : %s\n", username);
        
        fprintf(fp, "\n----------------------------------------------------------------------------------------------------------\n");
        fprintf(fp, "                                      EVENT INFORMATION\n");
        fprintf(fp, "----------------------------------------------------------------------------------------------------------\n");
        // Write event info
        fprintf(fp, "  (11) Event ID         : %d\n", e->id);
        fprintf(fp, "  (12) Event Name       : %s\n", e->name);
        fprintf(fp, "  (13) Event Date       : %s\n", e->date);
        fprintf(fp, "  (14) Venue            : %s\n", e->venue);
        fprintf(fp, "  (15) Category         : %s\n", e->category);

        // Calculate subtotal for file
        float subtotal = 0.0;
        int totalTickets = 0;

        if(b->vipTickets > 0) {
            subtotal += b->vipTickets * e->priceVIP;
            totalTickets += b->vipTickets;
        }
        if(b->regularTickets > 0) {
            subtotal += b->regularTickets * e->priceRegular;
            totalTickets += b->regularTickets;
        }
        if(b->studentTickets > 0) {
            subtotal += b->studentTickets * e->priceStudent;
            totalTickets += b->studentTickets;
        }

        // Write ticket breakdown
        fprintf(fp, "\n----------------------------------------------------------------------------------------------------------\n");
        fprintf(fp, "                                      TICKET BREAKDOWN\n");
        fprintf(fp, "----------------------------------------------------------------------------------------------------------\n");
        fprintf(fp, "  %-20s %10s %18s %20s\n", "Ticket Type", "Quantity", "Price (TK)", "Amount (TK)");
        fprintf(fp, "----------------------------------------------------------------------------------------------------------\n");

        if(b->vipTickets > 0) {
            fprintf(fp, "  %-25s %8d %15.2f %18.2f\n", 
                "VIP Ticket", b->vipTickets, e->priceVIP, b->vipTickets * e->priceVIP);
        }
        if(b->regularTickets > 0) {
            fprintf(fp, "  %-25s %8d %15.2f %18.2f\n", 
                "Regular Ticket", b->regularTickets, e->priceRegular, b->regularTickets * e->priceRegular);
        }
        if(b->studentTickets > 0) {
            fprintf(fp, "  %-25s %8d %15.2f %18.2f\n", 
                "Student Ticket", b->studentTickets, e->priceStudent, b->studentTickets * e->priceStudent);
        }

        fprintf(fp, "----------------------------------------------------------------------------------------------------------\n");
        fprintf(fp, "%-54s %18.2f\n", "Subtotal:", subtotal);
        if(b->discountAmount > 0) {
            fprintf(fp, "%-54s %18.2f\n", "Discount Applied:", -b->discountAmount);
            fprintf(fp, "Discount Cupon - %-54s\n", b->discountCode); 
        }
        fprintf(fp, "                                                    ═══════════════════════════\n");
        
        fprintf(fp, "%-54s %18.2f\n", "TOTAL AMOUNT:", b->totalAmount);
        fprintf(fp, "                                                    ═══════════════════════════\n\n\n");

        fprintf(fp,"\n               Thank you for choosing our Event Management System.\n");
        fprintf(fp,"             Download the receipt for more detailed information and records.\n");
        fprintf(fp,"               For support, contact: nazmulkarimabir2004@gmail.com\n");
        fprintf(fp,"==========================================================================================================\n\n");


        fclose(fp);
        printf("\nReceipt has been successfully saved as '%s'.\n", filename);
        printf("\nYou can now open this file in the project folder.\n");
    }
    getchar();
    pressEnter("user");
}






// ----- (8) REPORTING & ANALYTICS -----
// 8.1 generateRevenueReport() --- (Generate revenue report)
// manager case-12 
void generateRevenueReport() {
    printf("\n==========================================================================================================\n");
    printf("                                         REVENUE REPORT\n");
    printf("==========================================================================================================\n\n");
    
    float totalRevenue = 0;
    int totalVIPSold = 0, totalRegularSold = 0, totalStudentSold = 0;
    
    // Per-event breakdown
    for(int i = 0; i < eventCount; i++) {
        Event e = events[i];
        float eventRevenue = (e.soldVIP * e.priceVIP) +
                            (e.soldRegular * e.priceRegular) +
                            (e.soldStudent * e.priceStudent);
        
        // Apply discount
        eventRevenue = eventRevenue * (1 - e.discount / 100.0);
        
        totalRevenue += eventRevenue;
        totalVIPSold += e.soldVIP;
        totalRegularSold += e.soldRegular;
        totalStudentSold += e.soldStudent;
        
        printf("Event: %s (ID: %d)\n", e.name, e.id);
        printf("  VIP: %d sold | Regular: %d sold | Student: %d sold\n",
            e.soldVIP, e.soldRegular, e.soldStudent);
        printf("  Revenue: %.2f TK\n", eventRevenue);
        printf("----------------------------------------------------------------------------------------------------------\n");
    }
    
    printf("\n==========================================================================================================\n");
    printf("                                         SUMMARY\n");
    printf("==========================================================================================================\n");
    printf(" Total Events         : %d\n", eventCount);
    printf(" Total Bookings       : %d\n", bookingCount);
    printf(" Total VIP Tickets    : %d\n", totalVIPSold);
    printf(" Total Regular Tickets: %d\n", totalRegularSold);
    printf(" Total Student Tickets: %d\n", totalStudentSold);
    printf(" TOTAL REVENUE        : %.2f TK\n", totalRevenue);
    printf("==========================================================================================================\n\n");
    
    getchar();
    pressEnter("dashboard");
}



// 8.2 searchBookings() --- (Search bookings by criteria)
// manager case-11 
void searchBookings() {
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("                                         Search Bookings\n");
    printf("----------------------------------------------------------------------------------------------------------\n\n");
    
    printf("  (1) Search by Booking ID\n");
    printf("  (2) Search by Customer Name\n");
    printf("  (3) Search by Event ID\n\n");
    
    printf("Enter your choice: ");
    int choice = getInteger(1, 3);
    
    if(choice == 1) {
        printf("Enter Booking ID: ");
        int id = getInteger(1, 10000);
        int idx = findBookingIndex(id);
        
        if(idx != -1) {
            Booking b = bookings[idx];
            printf("\n----------------------------------------------------------------------------------------------------------\n");
            printf(" Booking ID       : %d\n", b.bookingID);
            printf(" Customer         : %s\n", b.customerName);
            printf(" Phone            : %s\n", b.customerPhone);
            printf(" Event ID         : %d\n", b.eventID);
            printf(" Tickets          : VIP: %d, Regular: %d, Student: %d\n", 
                b.vipTickets, b.regularTickets, b.studentTickets);
            printf(" Total Amount     : %.2f TK\n", b.totalAmount);
            printf("----------------------------------------------------------------------------------------------------------\n");
        } else {
            printf("Booking not found.\n");
        }
    }
    else if(choice == 2) {
        char name[50];
        getchar();
        printf("Enter Customer Name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
        toLowerCase(name);
        
        int found = 0;
        for(int i = 0; i < bookingCount; i++) {
            char customerName[50];
            strcpy(customerName, bookings[i].customerName);
            toLowerCase(customerName);
            
            if(strstr(customerName, name) != NULL) {
                Booking b = bookings[i];
                printf("\n[Booking #%d] %s | Event ID: %d | Total: %.2f TK\n",
                    b.bookingID, b.customerName, b.eventID, b.totalAmount);
                found = 1;
            }
        }
        if(!found) printf("No bookings found.\n");
    }
    else {
        printf("Enter Event ID: ");
        int eventID = getInteger(1, 1000);
        
        int found = 0;
        for(int i = 0; i < bookingCount; i++) {
            if(bookings[i].eventID == eventID) {
                Booking b = bookings[i];
                printf("\n[Booking #%d] %s | Tickets: V:%d R:%d S:%d | %.2f TK\n",
                    b.bookingID, b.customerName, b.vipTickets, 
                    b.regularTickets, b.studentTickets, b.totalAmount);
                found = 1;
            }
        }
        if(!found) printf("No bookings found for this event.\n");
    }
    
    getchar();
    pressEnter("dashboard");
}




// ----- (9) BOOKING OPERATIONS -----
// --- 9.1 Booking Modification ----
// --- 9.1.1 cancelBooking() --- (Cancel/delete booking)
// manager case-10 / user case-7
void cancelBooking(const char *username, const char *role) {
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    if(strcmp(role, "manager") == 0) {
        printf("                                         Delete Booking\n");
    } else {
        printf("                                         Cancel My Booking\n");
    }
    printf("----------------------------------------------------------------------------------------------------------\n\n");
    
    // If user, first show their bookings
    if(strcmp(role, "user") == 0) {
        printf("Your Bookings:\n");
        int found = 0;
        for(int i = 0; i < bookingCount; i++) {
            if(strcmp(bookings[i].bookedBy, username) == 0) {
                printf("  [%d] %s - Event: %s | Total: %.2f TK\n",
                    bookings[i].bookingID,
                    bookings[i].customerName,
                    events[findEventIndexByID(bookings[i].eventID)].name,
                    bookings[i].totalAmount);
                found = 1;
            }
        }
        if(!found) {
            printf("You have no bookings to cancel.\n");
            pressEnter("dashboard");
            return;
        }
        printf("\n");
    }
    
    printf("Enter Booking ID to %s: ", strcmp(role, "manager") == 0 ? "delete" : "cancel");
    int bookingID = getInteger(1, 10000);
    
    int idx = findBookingIndex(bookingID);
    if(idx == -1) {
        printf("Booking not found.\n");
        pressEnter("tryAgain");
        return;
    }
    
    Booking *b = &bookings[idx];
    
    // If user, check ownership
    if(strcmp(role, "user") == 0 && strcmp(b->bookedBy, username) != 0) {
        printf("You can only cancel your own bookings.\n");
        pressEnter("dashboard");
        return;
    }
    
    // Show booking details
    printf("\nBooking Details:\n");
    printf("----------------------------------------------------------------------------------------------------------\n");
    printf(" Booking ID       : %d\n", b->bookingID);
    printf(" Customer         : %s\n", b->customerName);
    printf(" Phone            : %s\n", b->customerPhone);
    printf(" VIP Tickets      : %d\n", b->vipTickets);
    printf(" Regular Tickets  : %d\n", b->regularTickets);
    printf(" Student Tickets  : %d\n", b->studentTickets);
    printf(" Total Amount     : %.2f TK\n", b->totalAmount);
    printf("----------------------------------------------------------------------------------------------------------\n\n");
    
    // Confirmation
    printf("Are you sure you want to %s this booking? (1=Yes, 0=No): ",
        strcmp(role, "manager") == 0 ? "delete" : "cancel");
    int confirm = getInteger(0, 1);
    
    if(confirm == 0) {
        printf("\nOperation cancelled.\n");
        pressEnter("dashboard");
        return;
    }
    
    // Restore seats to event
    int eventIdx = findEventIndexByID(b->eventID);
    if(eventIdx != -1) {
        events[eventIdx].availableVIPSeats += b->vipTickets;
        events[eventIdx].availableRegularSeats += b->regularTickets;
        events[eventIdx].availableStudentSeats += b->studentTickets;
        events[eventIdx].soldVIP -= b->vipTickets;
        events[eventIdx].soldRegular -= b->regularTickets;
        events[eventIdx].soldStudent -= b->studentTickets;
        saveEvents();
    }
    
    // Delete the booking by shifting array
    for(int i = idx; i < bookingCount - 1; i++) {
        bookings[i] = bookings[i + 1];
    }
    bookingCount--;
    saveBookings();
    
    printf("\n✓ Booking %s successfully!\n", 
        strcmp(role, "manager") == 0 ? "deleted" : "cancelled");
    
    if(strcmp(role, "user") == 0) {
        printf("Your tickets have been cancelled and seats have been restored.\n");
    }
    
    getchar();
    if(strcmp(role, "manager") == 0) {
        pressEnter("manager");
    } else {
        pressEnter("user");
    }
}





// case - 9/6 editBooking
void editBooking(const char *username, const char *role) {
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("                                         Edit Booking\n");
    printf("----------------------------------------------------------------------------------------------------------\n\n");
    
    printf("Enter Booking ID to edit: ");
    int bookingID = getInteger(1, 10000);
    
    int idx = findBookingIndex(bookingID);
    if(idx == -1) {
        printf("Booking not found.\n");
        pressEnter("tryAgain");
        return;
    }
    
    Booking *b = &bookings[idx];
    
    // If user, check ownership
    if(strcmp(role, "user") == 0 && strcmp(b->bookedBy, username) != 0) {
        printf("You can only edit your own bookings.\n");
        pressEnter("dashboard");
        return;
    }
    
    int eventIdx = findEventIndexByID(b->eventID);
    
    if(eventIdx == -1) {
        printf("Associated event has been deleted. Cannot edit booking.\n");
        pressEnter("dashboard");
        return;
    }
    
    Event *e = &events[eventIdx];
    
    // Restore seats before editing
    e->availableVIPSeats += b->vipTickets;
    e->availableRegularSeats += b->regularTickets;
    e->availableStudentSeats += b->studentTickets;
    e->soldVIP -= b->vipTickets;
    e->soldRegular -= b->regularTickets;
    e->soldStudent -= b->studentTickets;
    
    printf("\nCurrent Booking Details:\n");
    printf("Customer: %s | VIP: %d, Regular: %d, Student: %d | Total: %.2f TK\n",
        b->customerName, b->vipTickets, b->regularTickets, b->studentTickets, b->totalAmount);
    
    printf("\nAvailable Seats - VIP: %d, Regular: %d, Student: %d\n",
        e->availableVIPSeats, e->availableRegularSeats, e->availableStudentSeats);
    
    printf("Enter NEW number of VIP tickets (0-%d): ", e->availableVIPSeats);
    b->vipTickets = getInteger(0, e->availableVIPSeats);
    
    printf("Enter NEW number of Regular tickets (0-%d): ", e->availableRegularSeats);
    b->regularTickets = getInteger(0, e->availableRegularSeats);
    
    printf("Enter NEW number of Student tickets (0-%d): ", e->availableStudentSeats);
    b->studentTickets = getInteger(0, e->availableStudentSeats);
    
    // Recalculate
    float subtotal = (b->vipTickets * e->priceVIP) +
                     (b->regularTickets * e->priceRegular) +
                     (b->studentTickets * e->priceStudent);
    
    b->discountAmount = 0;
    if(strlen(b->discountCode) > 0 && validateDiscountCode(eventIdx, b->discountCode)) {
        b->discountAmount = subtotal * (e->discount / 100.0);
    }
    
    b->totalAmount = subtotal - b->discountAmount;
    
    // Update seats
    e->availableVIPSeats -= b->vipTickets;
    e->availableRegularSeats -= b->regularTickets;
    e->availableStudentSeats -= b->studentTickets;
    e->soldVIP += b->vipTickets;
    e->soldRegular += b->regularTickets;
    e->soldStudent += b->studentTickets;
    
    saveBookings();
    saveEvents();
    
    printf("\n✓ Booking updated successfully! New total: %.2f TK\n", b->totalAmount);
    getchar();
    pressEnter("dashboard");
}



// case - 8/5 view my booking 
void viewMyBookings(const char *username, const char *role) {
    printf("\n==========================================================================================================\n");
    if(strcmp(role, "manager") == 0) {
        printf("                                           All Bookings List\n");
    } else {
        printf("                                           My Bookings\n");
    }
    printf("==========================================================================================================\n");
    
    if(bookingCount == 0) {
        printf("\nNo bookings found.\n");
        pressEnter("dashboard");
        return;
    }
    
    int found = 0;
    for(int i = 0; i < bookingCount; i++) {
        Booking b = bookings[i];
        
        // If user, only show their bookings
        if(strcmp(role, "user") == 0 && strcmp(b.bookedBy, username) != 0) {
            continue;
        }
        
        found = 1;
        int eventIdx = findEventIndexByID(b.eventID);
        
        printf("\n                                         Booking #%d", b.bookingID);
        printf("\n----------------------------------------------------------------------------------------------------------\n");
        printf(" Customer Name    : %s\n", b.customerName);
        printf(" Phone            : %s\n", b.customerPhone);
        printf(" Email            : %s\n", b.customerEmail);
        
        if(eventIdx != -1) {
            printf(" Event            : %s (ID: %d)\n", events[eventIdx].name, b.eventID);
        } else {
            printf(" Event ID         : %d (Event Deleted)\n", b.eventID);
        }
        
        printf(" VIP Tickets      : %d\n", b.vipTickets);
        printf(" Regular Tickets  : %d\n", b.regularTickets);
        printf(" Student Tickets  : %d\n", b.studentTickets);
        printf(" Payment Method   : %s\n", b.paymentMethod);
        
        if(b.discountAmount > 0) {
            printf(" Discount Saved   : %.2f TK\n", b.discountAmount);
        }
        
        printf(" Total Amount     : %.2f TK\n", b.totalAmount);
        printf(" Booking Date     : %s\n", b.bookingDate);
        
        if(strcmp(role, "manager") == 0) {
            printf(" Booked By        : %s\n", b.bookedBy);
        }
        
        printf("----------------------------------------------------------------------------------------------------------");
    }
    
    if(!found && strcmp(role, "user") == 0) {
        printf("\nYou have no bookings yet.\n");
    }
    
    printf("\n\n");
    getchar();
    pressEnter("dashboard");
}




// Manager case-3 / User case-2: Book tickets for an event
// Handles ticket booking process from event selection to payment
void bookTickets(const char *bookedBy, const char *role) {
    // Print appropriate header based on user role
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    if(strcmp(role, "manager") == 0) {
        printf("                                    Sell Tickets / Add Booking\n");
    } else {
        printf("                                       Book Event Tickets\n");
    }
    printf("----------------------------------------------------------------------------------------------------------\n\n");

    // Check if any events exist
    if(eventCount == 0) {
        printf("No events available.\n");
        pressEnter("dashboard");
        return;
    }

    // Step 1: Show all available events and let user choose
    // Print header
printf("\n==========================================================================================================\n");
printf("                                     AVAILABLE EVENTS\n");
printf("==========================================================================================================\n");
printf(" ID  | Event Name                          | Date       | VIP  | Regular     | Student     | Discount\n");
printf("----------------------------------------------------------------------------------------------------------\n");

for (int i = 0; i < eventCount; i++) {
    printf("%-4d | %-35s | %-10s | %-4d | %-11d | %-11d | ",
           events[i].id,
           events[i].name,
           events[i].date,
           events[i].availableVIPSeats,
           events[i].availableRegularSeats,
           events[i].availableStudentSeats);

    // Show discount if available
    if (events[i].discount > 0 && strlen(events[i].discountNote) > 0 && strcmp(events[i].discountNote, "N/A") != 0) {
        printf("%2.0f%% (%s)\n", events[i].discount, events[i].discountNote);
    } else {
        printf("N/A\n");
    }
}

printf("==========================================================================================================\n\n");  

    printf("\nEnter Event ID: ");
    int eventID = getInteger(1, 1000);
    
    // Validate event exists
    int eventIdx = findEventIndexByID(eventID);
    if(eventIdx == -1) {
        printf("Event not found.\n");
        pressEnter("tryAgain");
        return;
    }
    Event *e = &events[eventIdx];

    // Step 2: Initialize booking with basic info
    Booking b;
    b.bookingID = getNextBookingID();
    b.eventID = eventID;
    strcpy(b.bookedBy, bookedBy);

    // Step 3: Get customer details (name, phone, email)
    b.bookingID = getNextBookingID();
    b.eventID = eventID;
    strcpy(b.bookedBy, bookedBy);
    getchar();  
    printf("Enter Your Name: ");
    fgets(b.customerName, sizeof(b.customerName), stdin);
    b.customerName[strcspn(b.customerName, "\n")] = '\0';
    printf("Enter Your Phone: ");
    fgets(b.customerPhone, sizeof(b.customerPhone), stdin);
    b.customerPhone[strcspn(b.customerPhone, "\n")] = '\0';
    printf("Enter Your Email: ");
    fgets(b.customerEmail, sizeof(b.customerEmail), stdin);
    b.customerEmail[strcspn(b.customerEmail, "\n")] = '\0';

    // Step 4: Get ticket quantities for each type
    // Ticket selection
    printf("\nAvailable Seats - VIP: %d, Regular: %d, Student: %d\n",
        e->availableVIPSeats, e->availableRegularSeats, e->availableStudentSeats);
    printf("Enter number of VIP tickets (0-%d): ", e->availableVIPSeats);
    b.vipTickets = getInteger(0, e->availableVIPSeats);
    printf("Enter number of Regular tickets (0-%d): ", e->availableRegularSeats);
    b.regularTickets = getInteger(0, e->availableRegularSeats);
    printf("Enter number of Student tickets (0-%d): ", e->availableStudentSeats);
    b.studentTickets = getInteger(0, e->availableStudentSeats);
    if(b.vipTickets == 0 && b.regularTickets == 0 && b.studentTickets == 0) {
        printf("\nNo tickets selected. Booking cancelled.\n");
        pressEnter("dashboard");
        return;
    }
    getchar();  


    // Step 5: Calculate price and handle discount
    float subtotal = (b.vipTickets * e->priceVIP) +
                     (b.regularTickets * e->priceRegular) +
                     (b.studentTickets * e->priceStudent);
    printf("\n----------------------------------------------------------------------------------------------------------\n");

     printf("Subtotal: %.2f TK\n", subtotal);
    // Show discount info if available
    if(e->discount > 0 && strlen(e->discountNote) > 0 && strcmp(e->discountNote, "N/A") != 0) {
        float potentialSavings = subtotal * (e->discount / 100.0);
        printf("\n*** DISCOUNT AVAILABLE! ***\n");
        printf("Apply discount code to save %.2f TK (%.0f%% off)\n", potentialSavings, e->discount);
        printf("Discount Code Hint: %s\n", e->discountNote);
    }
    printf("----------------------------------------------------------------------------------------------------------\n");
    // Discount code input
    printf("\nEnter discount code (press Enter to skip): ");
    fgets(b.discountCode, sizeof(b.discountCode), stdin);
    b.discountCode[strcspn(b.discountCode, "\n")] = '\0';

    // Calculate discount
    b.discountAmount = 0;
    if(validateDiscountCode(eventIdx, b.discountCode)) {
        b.discountAmount = subtotal * (e->discount / 100.0);
        printf("\n✓✓✓ Discount code accepted! You saved %.2f TK! ✓✓✓\n", b.discountAmount);
    } else if(strlen(b.discountCode) > 0) {
        printf("\n✗ Invalid discount code. Proceeding without discount.\n");
        strcpy(b.discountCode, "");
    } else {
        printf("\nNo discount code applied.\n");
    }
    
    b.totalAmount = subtotal - b.discountAmount;
    
    // Payment method
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("Select payment method:\n");
    printf("  (1) Cash\n");
    printf("  (2) Card\n");
    printf("  (3) Mobile Banking\n");
    printf("Choice: ");
    int payChoice = getInteger(1, 3);
    
    if(payChoice == 1) strcpy(b.paymentMethod, "Cash");
    else if(payChoice == 2) strcpy(b.paymentMethod, "Card");
    else strcpy(b.paymentMethod, "Mobile Banking");
    
    getCurrentDate(b.bookingDate);
    getCurrentTime(b.bookingTime);
    
    // Update event seats
    e->availableVIPSeats -= b.vipTickets;
    e->availableRegularSeats -= b.regularTickets;
    e->availableStudentSeats -= b.studentTickets;
    e->soldVIP += b.vipTickets;
    e->soldRegular += b.regularTickets;
    e->soldStudent += b.studentTickets;
    
    // Save
    bookings[bookingCount++] = b;
    saveBookings();
    saveEvents();


        // Confirmation
    printf("\n==========================================================================================================\n");
    printf("                                    BOOKING CONFIRMATION\n");
    printf("==========================================================================================================\n");
    printf(" Booking ID       : %d\n", b.bookingID);
    printf(" Customer         : %s\n", b.customerName);
    printf(" Event            : %s\n", e->name);
    printf("\n");
    
    if(b.vipTickets > 0) {
        printf(" VIP Tickets      : %d x %.2f = %.2f TK\n", b.vipTickets, e->priceVIP, b.vipTickets * e->priceVIP);
    }
    if(b.regularTickets > 0) {
        printf(" Regular Tickets  : %d x %.2f = %.2f TK\n", b.regularTickets, e->priceRegular, b.regularTickets * e->priceRegular);
    }
    if(b.studentTickets > 0) {
        printf(" Student Tickets  : %d x %.2f = %.2f TK\n", b.studentTickets, e->priceStudent, b.studentTickets * e->priceStudent);
    }
    
    printf("                    ---------------------------\n");
    printf(" Subtotal         : %.2f TK\n", subtotal);
    
    if(b.discountAmount > 0) {
        printf(" Discount         : -%.2f TK (Code: %s)\n", b.discountAmount, b.discountCode);
        printf("                    ---------------------------\n");
    }
    
    printf(" Payment Method   : %s\n", b.paymentMethod);
    printf(" TOTAL AMOUNT     : %.2f TK\n", b.totalAmount);
    printf("==========================================================================================================\n");
    
    if(b.discountAmount > 0) {
        printf("\n Congratulations! You saved %.2f TK with your discount code!\n", b.discountAmount);
    }
    
    printf("\n Booking successfully created!\n");
    
    getchar();
    if(strcmp(role, "manager") == 0) {
        pressEnter("manager");
    } else {
        pressEnter("user");
    }

}





// Comparison functions for qsort

// Compare by date (DD/MM/YYYY format)
int compareDates(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    
    int day1, month1, year1;
    int day2, month2, year2;
    
    sscanf(e1->date, "%d/%d/%d", &day1, &month1, &year1);
    sscanf(e2->date, "%d/%d/%d", &day2, &month2, &year2);
    
    // Compare year first
    if (year1 != year2) return year1 - year2;
    // Then month
    if (month1 != month2) return month1 - month2;
    // Finally day
    return day1 - day2;
}

// Compare by Event ID (ascending)
int compareID(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    return e1->id - e2->id;
}


// Compare by VIP price (ascending)
int compareVIPPriceAsc(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    
    if (e1->priceVIP < e2->priceVIP) return -1;
    if (e1->priceVIP > e2->priceVIP) return 1;
    return 0;
}


// Compare by VIP price (descending)
int compareVIPPriceDesc(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    
    if (e1->priceVIP > e2->priceVIP) return -1;
    if (e1->priceVIP < e2->priceVIP) return 1;
    return 0;
}


// Compare by Regular price (ascending)
int compareRegularPriceAsc(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    
    if (e1->priceRegular < e2->priceRegular) return -1;
    if (e1->priceRegular > e2->priceRegular) return 1;
    return 0;
}


// Compare by Regular price (descending)
int compareRegularPriceDesc(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    
    if (e1->priceRegular > e2->priceRegular) return -1;
    if (e1->priceRegular < e2->priceRegular) return 1;
    return 0;
}


// Compare by Student price (ascending)
int compareStudentPriceAsc(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    
    if (e1->priceStudent < e2->priceStudent) return -1;
    if (e1->priceStudent > e2->priceStudent) return 1;
    return 0;
}


// Compare by Student price (descending)
int compareStudentPriceDesc(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    
    if (e1->priceStudent > e2->priceStudent) return -1;
    if (e1->priceStudent < e2->priceStudent) return 1;
    return 0;
}


// Compare by name (alphabetically)
int compareName(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    return strcmp(e1->name, e2->name);
}


// Compare by category (alphabetically)
int compareCategory(const void *a, const void *b) {
    Event *e1 = (Event *)a;
    Event *e2 = (Event *)b;
    return strcmp(e1->category, e2->category);
}



// case - 6/3 sortEvents
void sortEvents() {
    if(eventCount == 0) {
        printf("\nNo events available to sort.\n");
        pressEnter("dashboard");
        return;
    }

    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("                                          Sort Events Menu\n");
    printf("----------------------------------------------------------------------------------------------------------\n\n");

    printf("  Choose how you would like to sort the events:\n\n");
    printf("----------------------------------------------------------------------------------------------------------\n");
    printf("  (1) By Date (Earliest to Latest)\n");
    printf("  (2) By Event Name (A-Z)\n");
    printf("  (3) By Category (A-Z)\n");
    printf("  (4) By VIP Ticket Price (Low to High)\n");
    printf("  (5) By VIP Ticket Price (High to Low)\n");
    printf("  (6) By Regular Ticket Price (Low to High)\n");
    printf("  (7) By Regular Ticket Price (High to Low)\n");
    printf("  (8) By Student Ticket Price (Low to High)\n");
    printf("  (9) By Student Ticket Price (High to Low)\n");
    printf("----------------------------------------------------------------------------------------------------------\n\n");

    printf("Enter your choice (1-9) -> ");
    int choice = getInteger(1, 9);
    // Sort a LOCAL COPY, not the real events[] array, so the original
    // ID order is preserved for View All Events and everything else.
    Event sortedEvents[MAX_EVENTS];
    memcpy(sortedEvents, events, sizeof(Event) * eventCount);

    switch(choice) {
        case 1:
            qsort(sortedEvents, eventCount, sizeof(Event), compareDates);
            printf("\n✓ Events sorted by Date (Earliest to Latest)\n");
            break;
        case 2:
            qsort(sortedEvents, eventCount, sizeof(Event), compareName);
            printf("\n✓ Events sorted by Name (A-Z)\n");
            break;
        case 3:
            qsort(sortedEvents, eventCount, sizeof(Event), compareCategory);
            printf("\n✓ Events sorted by Category (A-Z)\n");
            break;
        case 4:
            qsort(sortedEvents, eventCount, sizeof(Event), compareVIPPriceAsc);
            printf("\n✓ Events sorted by VIP Price (Low to High)\n");
            break;
        case 5:
            qsort(sortedEvents, eventCount, sizeof(Event), compareVIPPriceDesc);
            printf("\n✓ Events sorted by VIP Price (High to Low)\n");
            break;
        case 6:
            qsort(sortedEvents, eventCount, sizeof(Event), compareRegularPriceAsc);
            printf("\n✓ Events sorted by Regular Price (Low to High)\n");
            break;
        case 7:
            qsort(sortedEvents, eventCount, sizeof(Event), compareRegularPriceDesc);
            printf("\n✓ Events sorted by Regular Price (High to Low)\n");
            break;
        case 8:
            qsort(sortedEvents, eventCount, sizeof(Event), compareStudentPriceAsc);
            printf("\n✓ Events sorted by Student Price (Low to High)\n");
            break;
        case 9:
            qsort(sortedEvents, eventCount, sizeof(Event), compareStudentPriceDesc);
            printf("\n✓ Events sorted by Student Price (High to Low)\n");
            break;
        default:
            printf("\nInvalid choice.\n");
            pressEnter("dashboard");
            return;
    }
    printf("\n==========================================================================================================\n");
    printf("                                         Sorted Event List\n");
    printf("==========================================================================================================\n");
    
    for(int i = 0; i < eventCount; i++) {
        Event e = sortedEvents[i];
        printf("\n                                         Event #%d - ID: %d", i+1, e.id);
        printf("\n----------------------------------------------------------------------------------------------------------\n");
        printf(" Name             : %s\n", e.name);
        printf(" Date             : %s\n", e.date);
        printf(" Venue            : %s\n", e.venue);
        printf(" Category         : %s\n", e.category);
        printf(" VIP Price        : %.2f TK  (Available: %d/%d)\n", e.priceVIP, e.availableVIPSeats, e.totalVIPSeats);
        printf(" Regular Price    : %.2f TK  (Available: %d/%d)\n", e.priceRegular, e.availableRegularSeats, e.totalRegularSeats);
        printf(" Student Price    : %.2f TK  (Available: %d/%d)\n", e.priceStudent, e.availableStudentSeats, e.totalStudentSeats);
        if (e.discount > 0) {
            printf(" Discount         : %.0f%% - %s\n", e.discount, e.discountNote);
        }
        printf("----------------------------------------------------------------------------------------------------------");
    }
    
    printf("\n\n");
    getchar();
    pressEnter("dashboard");
}




// printEventDetails
void printEventDetails(int idx) {

    Event e = events[idx];

    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("                                            Details of Event-%d ",e.id);
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf(" (1)  ID                        : %d\n", e.id);
    printf(" (2)  Name                      : %s\n", e.name);
    printf(" (3)  Date                      : %s\n", e.date);
    printf(" (4)  Venue                     : %s\n", e.venue);
    printf(" (5)  Total VIP Seats           : %d\n", e.totalVIPSeats);
    printf(" (6)  Total Regular Seats       : %d\n", e.totalRegularSeats);
    printf(" (7)  Total Student Seats       : %d\n", e.totalStudentSeats);
    printf(" (8)  Available VIP Seats       : %d\n", e.availableVIPSeats);
    printf(" (9)  Available Regular Seats   : %d\n", e.availableRegularSeats);
    printf(" (10) Available Student Seats   : %d\n", e.availableStudentSeats);
    printf(" (11) VIP Ticket Price          : %.2f TK\n", e.priceVIP);
    printf(" (12) Regular Ticket Price      : %.2f TK\n", e.priceRegular);
    printf(" (13) Student Ticket Price      : %.2f TK\n", e.priceStudent);
    printf(" (14) Event Category            : %s\n", e.category);
    printf(" (15) Discount                  : %.2f\n", e.discount);
    printf(" (16) Discount Note             : %s", e.discountNote);
    printf("\n----------------------------------------------------------------------------------------------------------\n");

    return;
}


// manage case-5/ user case-2 
void searchEvents() {
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("                                          Event Search Dashboard\n");
    printf("----------------------------------------------------------------------------------------------------------\n\n");

    printf("   How would you like to search for an Event?");
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("  (1) Event ID\n");
    printf("  (2) Event Name\n");
    printf("  (3) Venue Name\n");
    printf("  (4) Event Date\n");      
    printf("  (5) Event Category\n");                                  
    printf("----------------------------------------------------------------------------------------------------------\n\n");

    printf("Enter you choice -> ");
    int choice = getInteger(1,5);
    char keyword[100];

    if (choice == 1) {
        printf("Enter Event ID to search -> ");
        int id = getInteger(1,1000);

        int idx = findEventIndexByID(id);

        if (idx != -1) {
            printEventDetails(idx);
        }
        else {
            printf("No Event Found in This ID.");
        }
    }
    else {
        printf("Enter Search Keyword -> ");
        getchar();
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = '\0';

        char keywordLower[100];
        strcpy(keywordLower, keyword);
        toLowerCase(keywordLower);

        int found = 0;
        for(int i = 0; i<eventCount; i++){
            Event e = events[i];

            char field[100];

            if (choice == 2) {
                strcpy(field, e.name);
            }
            else if (choice == 3) {
                strcpy(field, e.venue);
            }
            else if (choice == 4) {
                strcpy(field, e.date);
            }
            else {
                strcpy(field, e.category);
            }

            toLowerCase(field);

            if (strstr(field, keywordLower) != NULL) {
                printEventDetails(i);
                found = 1;
            }
        }
        if (!found) {
            printf("\nNo Matching Events Found.\n");
        }
    }
    pressEnter("dashboard");
}




// case - 4 delete event 
void deleteEvent() {
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("                                         Delete Event\n");
    printf("----------------------------------------------------------------------------------------------------------\n\n");
    
    printf("Enter the Event ID you want to Remove -> ");
    int id = getInteger(1, 1000);
    int idx = findEventIndexByID(id);

    if (idx == -1){
        printf("No Event found with the Given ID.\n");
        pressEnter("tryAgain");
        return;
    }

    // Check if there are bookings for this event
    int hasBookings = 0;
    for(int i = 0; i < bookingCount; i++) {
        if(bookings[i].eventID == id) {
            hasBookings = 1;
            break;
        }
    }

    if(hasBookings) {
        printf("\nWarning: This event has existing bookings.\n");
        printf("Are you sure you want to delete? (1=Yes, 0=No): ");
        int confirm = getInteger(0, 1);
        if(confirm == 0) {
            printf("Deletion cancelled.\n");
            pressEnter("manager");
            return;
        }
    }

    // Delete the event
    for(int i = idx; i < eventCount-1; i++) {
        events[i] = events[i+1];
    }
    eventCount--;
    saveEvents();
    
    printf("\nThe Event has been Removed Successfully.\n");
    pressEnter("manager");
}





// case - 3 editEvent
void editEvent() {
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("                                            EDIT EVENT DETAILS\n");
    printf("----------------------------------------------------------------------------------------------------------\n\n");

    printf("Enter Event ID to Edit -> ");
    int id = getInteger(1, 1000);

    int idx = findEventIndexByID(id);
    if (idx == -1) {
        printf("Event with ID %d Not Found.\n", id);
        pressEnter("tryAgain");
        return;
    }
    Event *e = &events[idx];

    int choice;
    char temp[100];

    do {
        printf("\nEditing Event [%d] %s\n", e->id, e->name);
        printf("\n----------------------------------------------------------------------------------------------------------\n");
        printf("                                     Event Editing Menu\n");
        printf("----------------------------------------------------------------------------------------------------------\n"); 
        printf(" (1) Name                     : %s\n", e->name);
        printf(" (2) Date                     : %s\n", e->date);
        printf(" (3) Venue                    : %s\n", e->venue);
        printf(" (4) Total VIP Seats          : %d\n", e->totalVIPSeats);
        printf(" (5) Total Regular Seats      : %d\n", e->totalRegularSeats);
        printf(" (6) Total Student Seats      : %d\n", e->totalStudentSeats);
        printf(" (7) VIP Ticket Price         : %.2f BDT\n", e->priceVIP);
        printf(" (8) Regular Ticket Price     : %.2f BDT\n", e->priceRegular);
        printf(" (9) Student Ticket Price     : %.2f BDT\n", e->priceStudent);
        printf(" (10) Event Category          : %s\n", e->category);
        printf(" (11) Discount                : %.0f\n", e->discount);
        printf(" (12) Discount Note           : %s\n", e->discountNote);
        printf(" (13) Finish Editing           \n");
        printf("----------------------------------------------------------------------------------------------------------\n"); 

        printf("Select what you want to change(1-13): ");
        choice = getInteger(1,13);

        switch(choice) {
            case 1:
                printf("New Name (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    strcpy(e->name, temp);
                }
                break;
            case 2:
                printf("New Date (DD/MM/YYYY, Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    strcpy(e->date, temp);
                }
                break;
            case 3:
                printf("New Venue (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    strcpy(e->venue, temp);
                }
                break;
            case 4:
                printf("New Total VIP Seats (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    e->totalVIPSeats = atoi(temp);
                }
                break;
            case 5:
                printf("New Total Regular Seats (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    e->totalRegularSeats = atoi(temp);
                }
                break;
            case 6:
                printf("New Total Student Seats (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    e->totalStudentSeats = atoi(temp);
                }
                break;
            case 7:
                printf("New Vip Ticket Price (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    e->priceVIP = atof(temp);
                }
                break;
            case 8:
                printf("New Regular Ticket Price (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    e->priceRegular = atof(temp);
                }
                break;
            case 9:
                printf("New Student Ticket Price (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    e->priceStudent = atof(temp);
                }
                break;
            case 10:
                printf("New Event Category (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    strcpy(e->category, temp);
                }
                break;
            case 11:
                printf("New Discount (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    e->discount = atof(temp);
                }
                break;
            case 12:
                printf("New Discount Note (Press Enter to Skip): ");
                getchar();
                fgets(temp, sizeof(temp), stdin);
                temp[strcspn(temp, "\n")] = '\0';
                if (strlen(temp) > 0){
                    strcpy(e->discountNote, temp);
                }
                break;
            case 13:
                break;
            default:
                printf("Oops! That's not a valid option. Please pick(1-11).");  
        }
    } while(choice != 13);

    saveEvents();
    printf("\nEvent details successfully updated.\n");
    getchar();
    pressEnter("manager");
}




// sub case of viewevents
void printSingleEvent(const Event *e) {
    printf("                                    Details of Event-%d\n", e->id);
    printf("----------------------------------------------------------------------------------------------------------\n");
    printf(" (1)  Event ID                  : %d\n", e->id);
    printf(" (2)  Name                      : %s\n", e->name);
    printf(" (3)  Date                      : %s\n", e->date);
    printf(" (4)  Venue                     : %s\n", e->venue);
    printf(" (5)  Total VIP Seats           : %d\n", e->totalVIPSeats);
    printf(" (6)  Total Regular Seats       : %d\n", e->totalRegularSeats);
    printf(" (7)  Total Student Seats       : %d\n", e->totalStudentSeats);
    printf(" (8)  Available VIP Seats       : %d\n", e->availableVIPSeats);
    printf(" (9)  Available Regular Seats   : %d\n", e->availableRegularSeats);
    printf(" (10) Available Student Seats   : %d\n", e->availableStudentSeats);
    printf(" (11) VIP Ticket Price          : %.2f TK\n", e->priceVIP);
    printf(" (12) Regular Ticket Price      : %.2f TK\n", e->priceRegular);
    printf(" (13) Student Ticket Price      : %.2f TK\n", e->priceStudent);
    printf(" (14) Event Category            : %s\n", e->category);
    printf(" (15) Discount                  : %.2f%%\n", e->discount);
    printf(" (16) Discount Note             : %s\n", e->discountNote);
    printf("----------------------------------------------------------------------------------------------------------\n");
}

// manager case-2/user case-1
void viewEvents() {
    printf("\n==========================================================================================================\n");
    printf("                                              All Event List\n");
    printf("==========================================================================================================\n");

    // Handle "No Events" Case
    if (eventCount == 0) {
        printf("\nWe apologize, but no events are currently available in the system.\n");
        pressEnter("dashboard");
        return;
    }

    // Sort a LOCAL COPY by Event ID, so the real events[] array order
    // (and anything else relying on it) stays untouched.
    Event idSortedEvents[MAX_EVENTS];
    memcpy(idSortedEvents, events, sizeof(Event) * eventCount);
    qsort(idSortedEvents, eventCount, sizeof(Event), compareID);

    for(int i = 0; i < eventCount; i++) {
        printSingleEvent(&idSortedEvents[i]);
    }
    printf("\nNumber of Events Currently Available: %d\n", eventCount);
    getchar();
    printf("\n");
    pressEnter("dashboard");
    return;
}




// case - 1 addEvent or Create Event
void addEvent() {

    Event e;
    
    getchar();
    // id,name,date,venue
    e.id = getNextEventID();
    printf("Enter Event Name: ");
    fgets(e.name, sizeof(e.name), stdin);
    e.name[strcspn(e.name, "\n")] = '\0';
    printf("Enter Event Date (DD/MM/YYYY): ");
    fgets(e.date, sizeof(e.date), stdin);
    e.date[strcspn(e.date, "\n")] = '\0';
    getchar();
    printf("Enter Event Venue: ");
    fgets(e.venue, sizeof(e.venue), stdin);
    e.venue[strcspn(e.venue, "\n")] = '\0';

    // totalSeats,availableSeats 
    printf("Enter Total VIP Seats: ");
    e.totalVIPSeats = getInteger(1,10000);
    e.availableVIPSeats = e.totalVIPSeats;
    printf("Enter Total Regular Seats: ");
    e.totalRegularSeats = getInteger(1,100000);
    e.availableRegularSeats = e.totalRegularSeats;
    printf("Enter Total Student Seats: ");
    e.totalStudentSeats = getInteger(1,10000);
    e.availableStudentSeats = e.totalStudentSeats;

    // Ticket Prices
    printf("Enter VIP Ticket Price: ");
    e.priceVIP = getFloat();
    printf("Enter Regular Ticket Price: ");
    e.priceRegular = getFloat();
    printf("Enter Student Ticket Price: ");
    e.priceStudent = getFloat();

    getchar();
    // category, discount, sold, discount note
    printf("Enter Event Category: ");
    fgets(e.category, sizeof(e.category), stdin);
    e.category[strcspn(e.category, "\n")] = '\0';
    printf("Enter Discount (Percentage): ");
    e.discount = getFloat();
    e.soldVIP = 0;
    e.soldRegular = 0;
    e.soldStudent = 0;
    getchar();
    printf("Enter Discount Note: ");
    fgets(e.discountNote, sizeof(e.discountNote), stdin);
    e.discountNote[strcspn(e.discountNote, "\n")] = '\0';

    // If Discount Note Empty Default Value 'N/A'
    if (strlen(e.discountNote) == 0) {
        strcpy(e.discountNote, "N/A");
    }

    events[eventCount++] = e;

    saveEvents();

    printf("\nEven has been successfully registered -> Event ID: %d.\n", e.id);
    pressEnter("manager");
}





// Manager Menu
void managerMenu(int userIndex) {

    while (1) {
        printf("\n----------------------------------------------------------------------------------------------------------\n");
        printf("                                       Welcome To Manager Dashboard              \n");
        printf("----------------------------------------------------------------------------------------------------------\n\n");

        printf("Please choose what you would like to do from the options below: \n\n");

        printf("----------------------------------------------------------------------------------------------------------\n");
        printf(" (1) Create a New Event  \n");
        printf(" (2) View All Events\n");
        printf(" (3) Edit Events Details\n");
        printf(" (4) Delete an Event\n");
        printf(" (5) Search for Events\n");
        printf(" (6) Sort Events\n");
        printf(" (7) Sell Tickets (Add Booking)\n");
        printf(" (8) View All Bookings\n");
        printf(" (9) Edit Existing Booking\n");
        printf(" (10) Delete Booking\n");
        printf(" (11) Search Bookings\n");
        printf(" (12) Generate Revenue Report\n");
        printf(" (13) Edit My Profile (Username/Password)\n");
        printf(" (14) Logout from Dashboard\n");
        printf("----------------------------------------------------------------------------------------------------------\n");

        printf("\nEnter your choice (1-14) -> ");
        int choice = getInteger(1,14);

       switch(choice) {
            case 1: addEvent(); break;
            case 2: viewEvents(); break;                              
            case 3: editEvent(); break;
            case 4: deleteEvent(); break;
            case 5: searchEvents(); break;                            
            case 6: sortEvents(); break;                              
            case 7: viewMyBookings(users[userIndex].username, "manager"); break;  
            case 8: bookTickets(users[userIndex].username, "manager"); break;     
            case 9: editBooking(users[userIndex].username, "manager"); break;     
            case 10: cancelBooking(users[userIndex].username, "manager"); break;  
            case 11: searchBookings(); break;
            case 12: generateRevenueReport(); break;
            case 13: editProfile(userIndex); break;                   
            case 14: 
                printf("\nLogging out...\n");
                return;
        }
    }
    return ;
}



// ============================================================================================================
// USER DASHBOARD - Main Menu for Regular Users
// ============================================================================================================
// This function displays the user dashboard and handles all user interactions.
// Regular users can:
//   - Browse and search for events
//   - Book tickets for events they're interested in
//   - Manage their bookings (view, edit, cancel)
//   - Get ticket receipts for their purchases
//   - Update their profile information
//
// Parameters:
//   userIndex - The index of the logged-in user in the users array
// 
// Note: This menu loops continuously until user chooses to logout (option 10)
// ============================================================================================================

void userMenu(int userIndex) {  

    // Keep showing the dashboard until user decides to logout
    while (1) {
        // Display dashboard header with personalized greeting
        printf("\n----------------------------------------------------------------------------------------------------------\n");
        printf("                                       Welcome To User Dashboard\n");
        printf("----------------------------------------------------------------------------------------------------------\n\n");
        
        printf("Hello, %s! What would you like to do?\n\n", users[userIndex].username);
        
        // Display all available options for regular users
        printf("----------------------------------------------------------------------------------------------------------\n");
        printf(" (1) View All Events\n");            // Browse complete list of upcoming events
        printf(" (2) Search Events\n");              // Find specific events by name, date, or location
        printf(" (3) Sort Events\n");                // Organize events by date, price, or name
        printf(" (4) Book Tickets\n");               // Purchase tickets for an event
        printf(" (5) View My Bookings\n");           // See all tickets you've purchased
        printf(" (6) Edit My Booking\n");            // Modify existing booking details (like quantity)
        printf(" (7) Cancel My Booking\n");          // Cancel a booking and get refund
        printf(" (8) Get Ticket Receipt\n");         // Download/print receipt for your bookings 
        printf(" (9) Edit My Profile\n");
        printf(" (10) Logout\n");                      
        printf("----------------------------------------------------------------------------------------------------------\n\n");
        
        printf("Enter your choice (1-10) -> ");        
        int choice = getInteger(1, 10);                
        
        switch(choice) {
            case 1: viewEvents(); break;
            case 2: searchEvents(); break;
            case 3: sortEvents(); break;
            case 4: bookTickets(users[userIndex].username, "user"); break;
            case 5: viewMyBookings(users[userIndex].username, "user"); break;
            case 6: editBooking(users[userIndex].username, "user"); break;
            case 7: cancelBooking(users[userIndex].username, "user"); break;
            case 8: getTicket(users[userIndex].username); break;  
            case 9: editProfile(userIndex); break;
            case 10:
                printf("\nLogging out...\n");
                return;
        }
    }
}



// ============================================================================================================
// LOGIN & REGISTRATION SYSTEM
// ============================================================================================================
// This function handles the entire authentication flow for the Event Management System.
// It provides three main options:
//   1. Manager Login - For administrators to manage events and bookings
//   2. User Login - For customers to browse and book tickets
//   3. Registration - For new users to create an account
// 
// Returns: Index of logged-in user in the users array, or -1 if user exits
// ============================================================================================================

int loginMenu() {
    // Keep showing login menu until user successfully logs in or chooses to exit
    while (1) {
        // Display the main login menu header
        printf(CYAN"\n----------------------------------------------------------------------------------------------------------\n" RESET);
        printf(ITALIC BLUE"                                                Login Menu                                                \n" RESET);
        printf(CYAN"----------------------------------------------------------------------------------------------------------\n\n" RESET);

        // Show all available login/registration options
        printf(ITALIC GREEN"                                          (1) Manager Login\n");
        printf("                                          (2) User Login\n");
        printf("                                          (3) New User Registration\n");
        printf("                                          (4) Exit\n\n");

        printf("                                 > Reminder: Unauthorized access is prohibited <\n" RESET);
        printf("----------------------------------------------------------------------------------------------------------\n\n");

        printf(ITALIC MAGENTA"\nSelect an option -> " RESET);

        
        // Variables to store login credentials temporarily
        char username[50], password[50];
        int choice = getInteger(1,4); // Get user's menu choice (validates input between 1-4)

        // User chose to exit the program
        if (choice == 4) return -1;
        // ========================================================================================================
        // OPTION 1 & 2: LOGIN (Manager or User)
        // ========================================================================================================
        if (choice == 1 || choice == 2) {
            // Get username based on login type (Manager ID or User Name)
            if (choice == 1){
                // Manager login - uses "Manager ID" terminology
                printf("\n\n----------------------------------------------------------------------------------------------------------\n");
                printf(" -> Please enter your credentials to access full adminitrative privileges  \n");
                printf("----------------------------------------------------------------------------------------------------------\n");
                printf(ITALIC GREEN" (1) Enter your MANAGER ID: "RESET);
                getchar();  // Clear input buffer from previous getInteger()
                fgets(username, sizeof(username), stdin); 
                username[strcspn(username, "\n")] = '\0';   // Remove trailing newline character    
            }
            else{
                // Regular user login - uses "User Name" terminology
                printf(CYAN"\n----------------------------------------------------------------------------------------------------------\n" RESET);
                printf(ITALIC YELLOW" -> Enter your login details below to securly access your account and explore upcoming events \n"RESET);
                printf(CYAN"----------------------------------------------------------------------------------------------------------\n"RESET);
                printf(ITALIC GREEN" (1)Enter your USER Name: "RESET);
                getchar();  // Clear input buffer from previous getInteger()
                fgets(username, sizeof(username), stdin);
                username[strcspn(username, "\n")] = '\0';   // Remove trailing newline character
            }

            // Get password (same for both manager and user)
            printf(ITALIC GREEN" (2) Enter your Password: "RESET);
            fgets(password, sizeof(password), stdin);
            password[strcspn(password, "\n")] = '\0';   // Remove trailing newline character
        
            // Search through all registered users to find matching credentials
            for (int i = 0; i < userCount; i++) {
                // Check if username and password match
                if (strcmp(users[i].username, username) == 0 &&
                    strcmp(users[i].password, password) == 0)
                {
                    // Verify that the role matches the selected login type
                    // (prevents regular users from accessing manager menu and vice versa)
                    if ((choice == 1 && strcmp(users[i].role, "manager") == 0) ||
                        (choice == 2 && strcmp(users[i].role, "user") == 0))
                    {
                        // Manager successfully logged in
                        if (choice == 1) {
                            printf("\n%s Login Successful... ", printRole(users[i].role));
                            printf("\n----------------------------------------------------------------------------------------------------------\n");
                            printf("     Welcome, Nazmul Karim Abir. You now have full access to the Event Management & Ticketing System.\n");
                            printf("----------------------------------------------------------------------------------------------------------\n");
                            pressEnter("manager");
                            return i;   // Return user index to main function
                        }
                        else {
                            // Regular user successfully logged in
                            printf(ITALIC BLUE"\n%s Login Successful... ", printRole(users[i].role));
                            printf(CYAN"\n----------------------------------------------------------------------------------------------------------\n"RESET);
                            printf(ITALIC MAGENTA"                          Welcome, %s. You can now browse events and book tickets.\n"RESET,users[i].username);
                            printf(CYAN"----------------------------------------------------------------------------------------------------------\n\n"RESET);
                            pressEnter("user");
                            return i;   // Return user index to main function
                        }      
                    }       
                } 
            }
            // If we reach here, login failed - show appropriate error message
            if (choice == 1){
                printf("\nInvalid MANAGER ID or Password. Please try again.\n");
                pressEnter("tryAgain");
            }
            else {
                printf("\nInvalid User Name or Password. PLease try again.\n");
                pressEnter("tryAgain");
            }
        }
        // ========================================================================================================
        // OPTION 3: NEW USER REGISTRATION
        // ========================================================================================================
        else if (choice == 3) { // New User registration 
            printf(CYAN"\n\n----------------------------------------------------------------------------------------------------------\n"RESET);
            printf(ITALIC YELLOW"                                           NEW USER REGISTRATION                                       \n");
            printf("    Welcome, Complete Your Registration & Step Into a World of Exciting Events & Smooth Ticket Booking\n"RESET);
            printf(CYAN"----------------------------------------------------------------------------------------------------------\n"RESET);

            printf(ITALIC GREEN"\nPlease follow the steps below to complete your registration -> \n\n"RESET);
            printf(CYAN"----------------------------------------------------------------------------------------------------------\n"RESET);

            // Step 1: Get desired username from new user
            getchar();  // Clear input buffer
            printf(ITALIC MAGENTA"Step 1 -> Choose a unique USER Name: "RESET);
            fgets(username, sizeof(username), stdin);
            username[strcspn(username, "\n")] = '\0';   // Remove trailing newline
            printf(CYAN"----------------------------------------------------------------------------------------------------------\n"RESET);

            // Check if username is already taken by another user
            int exists = 0; // Flag to track if username exists
            for (int i = 0; i < userCount; i++) {
                if (strcmp(users[i].username, username) == 0){
                    exists = 1; // Username found - it's taken
                    break ; // No need to check further
                }
            }

            // Username already exists - ask user to try again
            if (exists) {
                printf("\nSorry, this USER Name is taken, Please try a different USER Name.\n");
                pressEnter("tryDifferent");
                continue;   // Restart the loop to show login menu again
            }

            // Step 2: Get password for new account
            printf(ITALIC MAGENTA"Step 2 -> Now, choose a secure password: "RESET);
            fgets(password, sizeof(password), stdin);
            password[strcspn(password, "\n")] = '\0';   // Remove trailing newline
            printf(CYAN"----------------------------------------------------------------------------------------------------------\n"RESET);

            // Create new user account and save to users array
            strcpy(users[userCount].username, username);
            strcpy(users[userCount].password, password);
            strcpy(users[userCount].role, "user");  // All new registrations are regular users (not managers)

            userCount++;    // Increment total user count

            // Save updated user list to file so data persists
            saveUsers();
            printf(ITALIC BLUE"\nCongratulations, Your registration is now Complete.\n");
            printf("You can now access your account with your USER Name and Password and start exploring exciting events.\n"RESET);

            // Loop continues - user will see login menu again to actually log in
        }
    }
}





// Main Function - Entry point of the Event Management & Ticketing System
int main() {

    // Display welcome banner with project information
    printf(CYAN"\n==========================================================================================================\n" RESET);
    printf(ITALIC YELLOW"                                Welcome To Event Management & Ticketing System                            \n" RESET);
    printf(ITALIC YELLOW"                                  A CSE115 Lab Project by Nazmul Karim Abir                               \n" RESET);
    printf(CYAN"==========================================================================================================\n\n" RESET);

    // Load all data from files into memory at program startup
    loadUsers();        // Load user accounts (managers and regular users)
    loadEvents();       // Load all available events (concerts, sports, conferences, etc.)
    loadBookings();     // Load existing ticket bookings/reservations
    
    // Handle user authentication (login/register/exit)
    // Returns: user index if successful, -1 if user chose to exit
    int userIndex = loginMenu();

    // Check if user chose to exit from login menu
    if (userIndex == -1){
        printf("\nYou chose to exit. Don't forget to check our latest events next time.\n\n");
        return 0;
    } 

    // Route user to appropriate menu based on their role
    if (strcmp(users[userIndex].role, "manager") == 0) {
        // Manager has access to: create/edit/delete events, view all bookings, etc.
        managerMenu(userIndex);
    }
    else {
        // Regular user has access to: browse events, book tickets, view bookings, etc.
        userMenu(userIndex);
    }

    // Display goodbye message before program termination
    printf("\nThank you for using the Event Management System & Ticketing System.\n\n");
    return 0;
}

