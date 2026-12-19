#include<iostream>
#include<string>
#include<fstream>
#include<cctype>
using namespace std;

struct Item{
    int id;
    string name, category, description;
    string location, date, contact, status;
};

Item lost[500],found[500];
int lostcount=0,foundcount=0;

//THIS FUNCTION CONVERTS A WORD TO LOWERCASE
string lowercase(string word)
{
    for(int i=0;i<word.length();i++)
    {
        word[i]=tolower((unsigned char)word[i]);
    }
    return word;
}

//THIS FUNCTION CHCK CORRECT DATE FORMAT
bool validdate(string date)
{
    if(date.length()!=10){
		cout<<"Characters must be 10 including slashes"<<endl;
        return false;}

    if(date[2]!='/' || date[5]!='/'){
    	cout<<"You must enter slashes"<<endl;
        return false;}

    if(!isdigit(date[0]) || !isdigit(date[1]) || !isdigit(date[3]) || !isdigit(date[4]) || !isdigit(date[6]) || !isdigit(date[7]) || !isdigit(date[8]) || !isdigit(date[9])){
		cout<<"Must enter digits except the slashes"<<endl;
        return false;}

    int day=(date[0]-'0')*10+(date[1]-'0');
    int month=(date[3]-'0')*10+(date[4]-'0');

    if(day<1 || day>31){
		cout<<"Enter date between 1 and 31"<<endl;
        return false;}

    if(month<1 || month>12){
		cout<<"Enter month between 1 and 12"<<endl;
        return false;}
        
    return true;
}

//THIS FUNCTION CHECKS THE PHONE NUMBER FORMAT
bool validphone(string phone)
{
    if(phone.length()!=12 || phone[0]!='0' || phone[1]!='3' || phone[4]!='-'){
        cout<<"Phone number must be in 03xx-xxxxxxx format"<<endl;
        return false;
    }

    for(int i=0;i<12;i++){
        if(i==4)
            continue;

        if(!isdigit((unsigned char)phone[i])){
            cout<<"Phone number must contain digits in 03xx-xxxxxxx format"<<endl;
            return false;
        }
    }

    return true;
}

//THIS FUNCTION SAVES THE LOST ITEMS INTO THE FILE
void savelost()
{
    ofstream file("lost.txt");

    for(int i=0;i<lostcount;i++)
        {
            file<<lost[i].id<<endl;
            file<<lost[i].name<<endl;
            file<<lost[i].category<<endl;
            file<<lost[i].description<<endl;
            file<<lost[i].location<<endl;
            file<<lost[i].date<<endl;
            file<<lost[i].contact<<endl;
            file<<lost[i].status<<endl;
        }

    file.close();
}

//THIS FUNCTION LETS THE USER REPORT A LOST ITEM
void reportlost()
{
    if(lostcount>=500)
    {
        cout<<"\nNo more space"<<endl;
        return;
    }
    
    lost[lostcount].id=lostcount+1;
    
    cout<<"\n\nEnter Item name: ";
    getline(cin,lost[lostcount].name);
    lost[lostcount].name=lowercase(lost[lostcount].name);

    int cat;

    cout<<"\nSelect Item Category:"<<endl;
    cout<<"1. Electronics"<<endl;
    cout<<"2. Accessories"<<endl;
    cout<<"3. Clothing"<<endl;
    cout<<"4. Books and Stationery"<<endl;
    cout<<"5. ID Cards and Documents"<<endl;
    cout<<"6. Keys"<<endl;
    cout<<"7. Bags"<<endl;
    cout<<"8. Others"<<endl;

    cout<<"\nEnter your choice: ";
    cin>>cat;

    switch(cat)
    {
        case 1:
            lost[lostcount].category="Electronics";
            break;
        case 2:
            lost[lostcount].category="Accessories";
            break;
        case 3:
            lost[lostcount].category="Clothing";
            break;
        case 4:
            lost[lostcount].category="Books and Stationery";
            break;
        case 5:    
            lost[lostcount].category="ID Cards and Documents";
            break;
        case 6:
            lost[lostcount].category="Keys";
            break;
        case 7:
            lost[lostcount].category="Bags";
            break;
        case 8:
            lost[lostcount].category="Others";
            break;
        default:
            cout<<"\nInvalid category choice!"<<endl;
            return;
    }

    cin.ignore();

    cout<<"\nEnter Description: ";
    getline(cin,lost[lostcount].description);

    cout<<"\nEnter Location where lost: ";
    getline(cin,lost[lostcount].location);

	do{
    cout<<"\nEnter Date(DD/MM/YYYY): ";
    getline(cin,lost[lostcount].date);
    }while(validdate(lost[lostcount].date)==false);

    do{
        cout<<"\nEnter phone number (03xx-xxxxxxx): ";
        getline(cin,lost[lostcount].contact);
    }while(validphone(lost[lostcount].contact)==false);

    lost[lostcount].status="Unclaimed";

    lostcount+=1;

    savelost();

    cout<<"\n\nItem reported Successfully!!"<<endl;
    cout<<endl;
}

//THIS FUNCTION VIEWS THE LOST ITEMS
void viewlost()
{
    if(lostcount==0)
    {
        cout<<"\nNo Lost items found"<<endl;
        return;
    }

    for(int i=0;i<lostcount;i++)
        {
            cout<<"\n";
            cout<<"ID: "<<lost[i].id<<endl;
            cout<<"Item Name: "<<lost[i].name<<endl;
            cout<<"Item Category: "<<lost[i].category<<endl;
            cout<<"Item Description: "<<lost[i].description<<endl;
            cout<<"Item Lost Location: "<<lost[i].location<<endl;
            cout<<"Lost Item Reported Date: "<<lost[i].date<<endl;
            cout<<"Contact Information: "<<lost[i].contact<<endl;
            cout<<"Item Status: "<<lost[i].status<<endl;
            cout<<"----------------------"<<endl;
            cout<<endl;
        }
}

//THIS FUNCTION LOADS THE LOST ITEMS INTO STRUCTURES AND ARRAYS
void loadlost()
{
    ifstream file("lost.txt");

    while(file>>lost[lostcount].id)
        {
            file.ignore();

            getline(file, lost[lostcount].name);
            lost[lostcount].name=lowercase(lost[lostcount].name);
            getline(file, lost[lostcount].category);
            getline(file, lost[lostcount].description);
            getline(file, lost[lostcount].location);
            getline(file, lost[lostcount].date);
            getline(file, lost[lostcount].contact);
            getline(file, lost[lostcount].status);

            lostcount++;
        }
    file.close();
}

//THIS FUNCTION SAVES A FOUND ITEM
void savefound()
{
    ofstream file("found.txt");

    for(int i=0;i<foundcount;i++)
        {
            file<<found[i].id<<endl;
            file<<found[i].name<<endl;
            file<<found[i].category<<endl;
            file<<found[i].description<<endl;
            file<<found[i].location<<endl;
            file<<found[i].date<<endl;
            file<<found[i].contact<<endl;
            file<<found[i].status<<endl;
        }

    file.close();
}

//THIS FUNCTION HELPS THE USERS TO REPORT A FOUND ITEM
void reportfound()
{
    if(foundcount>=500)
    {
        cout<<"\nNo more space"<<endl;
        return;
    }

    found[foundcount].id=foundcount+1;

    cout<<"\n\nEnter Item name: ";
    getline(cin,found[foundcount].name);
    found[foundcount].name=lowercase(found[foundcount].name);

    int cat;

    cout<<"\nSelect Item Category:"<<endl;
    cout<<"1. Electronics"<<endl;
    cout<<"2. Accessories"<<endl;
    cout<<"3. Clothing"<<endl;
    cout<<"4. Books and Stationery"<<endl;
    cout<<"5. ID Cards and Documents"<<endl;
    cout<<"6. Keys"<<endl;
    cout<<"7. Bags"<<endl;
    cout<<"8. Others"<<endl;

    cout<<"\nEnter your choice: ";
    cin>>cat;

    switch(cat)
    {
        case 1:
            found[foundcount].category="Electronics";
            break;
        case 2:
            found[foundcount].category="Accessories";
            break;
        case 3:
            found[foundcount].category="Clothing";
            break;
        case 4:
            found[foundcount].category="Books and Stationery";
            break;
        case 5:    
            found[foundcount].category="ID Cards and Documents";
            break;
        case 6:
            found[foundcount].category="Keys";
            break;
        case 7:
            found[foundcount].category="Bags";
            break;
        case 8:
            found[foundcount].category="Others";
            break;
        default:
            cout<<"\nInvalid category choice!"<<endl;
            return;
    }

    cin.ignore();

    cout<<"\nEnter Description: ";
    getline(cin,found[foundcount].description);

    cout<<"\nEnter Location where found: ";
    getline(cin,found[foundcount].location);

    do{
    cout<<"\nEnter Date(DD/MM/YYYY): ";
    getline(cin,found[foundcount].date);
    }while(validdate(found[foundcount].date)==false);

    do{
        cout<<"\nEnter Contact(email or phone): ";
        getline(cin,found[foundcount].contact);

        if(found[foundcount].contact.find('@')!=string::npos)
            break;
    }while(validphone(found[foundcount].contact)==false);

    found[foundcount].status="Unclaimed";

    foundcount+=1;

    savefound();

    cout<<"\n\nItem reported Successfully!!"<<endl;
    cout<<endl;
}

//THIS FUNCTION VIEWS THE FOUND ITEMS.
void viewfound()
{
    if(foundcount==0)
    {
        cout<<"\nNo found items found"<<endl;
        return;
    }

    for(int i=0;i<foundcount;i++)
        {
            cout<<"\n";
            cout<<"ID: "<<found[i].id<<endl;
            cout<<"Item Name: "<<found[i].name<<endl;
            cout<<"Item Category: "<<found[i].category<<endl;
            cout<<"Item Description: "<<found[i].description<<endl;
            cout<<"Item Found Location: "<<found[i].location<<endl;
            cout<<"Found Item Reported Date: "<<found[i].date<<endl;
            cout<<"Contact Information: "<<found[i].contact<<endl;
            cout<<"Item Status: "<<found[i].status<<endl;
            cout<<"----------------------"<<endl;
            cout<<endl;
        }
}

//THIS FUNCTION LOADS THE FOUND ITEMS INTO STRUCTURES AND ARRAYS
void loadfound()
{
    ifstream file("found.txt");

    while(file>>found[foundcount].id)
        {
            file.ignore();

            getline(file, found[foundcount].name);
            found[foundcount].name=lowercase(found[foundcount].name);
            getline(file, found[foundcount].category);
            getline(file, found[foundcount].description);
            getline(file, found[foundcount].location);
            getline(file, found[foundcount].date);
            getline(file, found[foundcount].contact);
            getline(file, found[foundcount].status);

            foundcount++;
        }
    file.close();
}


//THIS FUNCTION SEARCHS THE LOST ITEMS
void searchlost()
{
    string search;

    cout<<"\n\nEnter the name of the item to search: ";
    getline(cin,search);
    search=lowercase(search);

    bool found=false;

    for(int i=0;i<lostcount;i++)
    {
        if(lowercase(lost[i].name)==search)
        {
            cout<<"\nItem Found!!"<<endl;
            cout<<"Item ID: "<<lost[i].id<<endl;
            cout<<"Name: "<<lost[i].name<<endl;
            cout<<"Category: "<<lost[i].category<<endl;
            cout<<"Description: "<<lost[i].description<<endl;
            cout<<"Location: "<<lost[i].location<<endl;
            cout<<"Date: "<<lost[i].date<<endl;
            cout<<"Contact: "<<lost[i].contact<<endl;
            cout<<"Status: "<<lost[i].status<<endl;

            found=true;
        }
    }

    if(found==false){
        cout<<"\nNo Item was Found"<<endl;
    }
}

//THIS FUNCTION FINDS IF THE LOST AND FOUND ITEMS MATCH
void findmatches()
{
    bool match=false;

    for(int i=0;i<lostcount;i++)
    {
        for(int j=0;j<foundcount;j++)
        {
            if(lowercase(lost[i].name)==lowercase(found[j].name))
            {
                cout<<"\n\n========== MATCH FOUND! =========="<<endl;

                cout<<"\nLost Item:"<<endl;
                cout<<"ID: "<<lost[i].id<<endl;
                cout<<"Name: "<<lost[i].name<<endl;
                cout<<"Location: "<<lost[i].location<<endl;
                cout<<"Contact Information: "<<lost[i].contact<<endl;

                cout<<"\nFound Item:"<<endl;
                cout<<"ID: "<<found[j].id<<endl;
                cout<<"Name: "<<found[j].name<<endl;
                cout<<"Location: "<<found[j].location<<endl;
                cout<<"Contact Information: "<<found[j].contact<<endl;

                cout<<"----------------------"<<endl;
                cout<<endl;

                match=true;
            }
        }
    }

    if(match==false)
    {
        cout<<"\nUnable to find any Matches"<<endl;
    }
}

//THIS FUNCTION UPDATES THE STATUS OF LOST OR FOUND ITEMS
void updatestatus()
{
    int ch, ID;
    bool lostitem=false,founditem=false;
    char confirm;

    cout<<"\n\n1. Update Lost Item Status Only"<<endl
        <<"2. Update Found Item Status Only"<<endl
        <<"3. Update Lost-Found Item Status"<<endl;

    cout<<"\nEnter your choice: ";
    cin>>ch;

    if(ch==1)
    {
        cout<<"\nEnter the Lost Item ID: ";
        cin>>ID;

        for(int i=0;i<lostcount;i++)
        {
            if(lost[i].id==ID)
            {
                lost[i].status="Claimed";
                lostitem=true;
                savelost();
                cout<<"\nLost Item status has been updated to Claimed"<<endl;
                break;
            }
        }

        if(lostitem==false)
            cout<<"\nNo Lost Item with this ID was found"<<endl;
    }

    else if(ch==2)
    {
        cout<<"\nEnter the Found Item ID: ";
        cin>>ID;

        for(int i=0;i<foundcount;i++)
        {
            if(found[i].id==ID)
            {
                found[i].status="Claimed";
                founditem=true;
                savefound();
                cout<<"\nFound Item status has been updated to Claimed"<<endl;
                break;
            }
        }

        if(founditem==false)
            cout<<"\nNo Found Item with this ID was found"<<endl;
    }

    else if(ch==3)
    {
        string itemname;
        int lostindex=-1,foundindex=-1;
        cin.ignore();

        cout<<"\nEnter the Item Name to search: ";
        getline(cin,itemname);
        itemname=lowercase(itemname);

        for(int i=0;i<lostcount;i++)
        {
            if(lowercase(lost[i].name)==itemname)
            {
                lostindex=i;
                break;
            }
        }

        for(int j=0;j<foundcount;j++)
        {
            if(lowercase(found[j].name)==itemname)
            {
                foundindex=j;
                break;
            }
        }

        if(lostindex!=-1 && foundindex!=-1)
        {
            cout<<"\n\nMatching items found!"<<endl;

            cout<<"\nLOST ITEM DETAILS:"<<endl;
            cout<<"ID: "<<lost[lostindex].id<<endl;
            cout<<"Name: "<<lost[lostindex].name<<endl;
            cout<<"Category: "<<lost[lostindex].category<<endl;
            cout<<"Description: "<<lost[lostindex].description<<endl;
            cout<<"Location: "<<lost[lostindex].location<<endl;
            cout<<"Date: "<<lost[lostindex].date<<endl;
            cout<<"Contact: "<<lost[lostindex].contact<<endl;
            cout<<"Status: "<<lost[lostindex].status<<endl;

            cout<<"\nFOUND ITEM DETAILS:"<<endl;
            cout<<"ID: "<<found[foundindex].id<<endl;
            cout<<"Name: "<<found[foundindex].name<<endl;
            cout<<"Category: "<<found[foundindex].category<<endl;
            cout<<"Description: "<<found[foundindex].description<<endl;
            cout<<"Location: "<<found[foundindex].location<<endl;
            cout<<"Date: "<<found[foundindex].date<<endl;
            cout<<"Contact: "<<found[foundindex].contact<<endl;
            cout<<"Status: "<<found[foundindex].status<<endl;

            cout<<"\nDo you want to update the status of both lost and found item?(y or n): ";
            cin>>confirm;

            if(confirm=='Y' || confirm=='y')
            {
                lost[lostindex].status="Found";
                found[foundindex].status="Claimed";

                savelost();
                savefound();

                cout<<"\nBoth item statuses updated successfully!"<<endl;
            }
            else
            {
                cout<<"\nStatus update cancelled."<<endl;
            }
        }
        else if(lostindex!=-1 && foundindex==-1)
        {
            cout<<"\nLost item was found, but no matching Found item exists!"<<endl;
        }
        else if(lostindex==-1 && foundindex!=-1)
        {
            cout<<"\nFound item exists, but no matching Lost item exists!"<<endl;
        }
        else
        {
            cout<<"\nItem not found in either list!"<<endl;
        }
    }
}

int main()
{
    cout<<"\n\n==================================================="<<endl;
    cout<<"===== CAMPUS LOST AND FOUND MANAGEMENT SYSTEM ====="<<endl;
    cout<<"==================================================="<<endl;
    cout<<"\nMade By: SYED ABDULLAH FATIMI and HASSAN RIAZ "<<endl;

    loadlost();
    loadfound();

    int choice;
    do {

        cout<<"\n\n1. Report Lost Item"<<endl
            <<"2. Report Found Item"<<endl
            <<"3. View Lost Item"<<endl
            <<"4. View Found Item"<<endl
            <<"5. Search for a Lost Item"<<endl
            <<"6. Find matches"<<endl
            <<"7. Update Status"<<endl
            <<"8. Exit Program"<<endl;

        cout<<"\nEnter Your Choice: ";
        if(!(cin>>choice)){
        	cin.clear();
        	cin.ignore(10000, '\n');
        	cout<<"\ninvalid input, enter a number"<<endl;
        	continue;
		}
		cin.ignore();

        if(choice==1){
            reportlost();}
        else if(choice==2){
            reportfound();}
        else if(choice==3){
            viewlost();}
        else if(choice==4){
            viewfound();}
        else if(choice==5)
            searchlost();
        else if(choice==6)
            findmatches();
        else if(choice==7)
            updatestatus();
        else if(choice==8)
        {
            cout<<"\nExiting"<<endl;
            return 0;
        }
        else{
            cout<<"\nInvalid Input. Enter again"<<endl;}
    } while(choice!=8);
}