#include<iostream>
#include<stdio.h>
#include<conio.h>
#include<process.h>
#include<fstream>
#include<string.h>
#include<stdlib.h>
#include<time.h>

using namespace std;
int main_exit;

void fordelay(int j)
{   
	int i;
    for(i=0;i<j;i++);
}

const std::string currentdatetime() {
    time_t     now = time(0);
    struct tm  tstruct;
    char       buf[80];
    tstruct = *localtime(&now);
    // Visit http://en.cppreference.com/w/cpp/chrono/c/strftime
    // for more information about date/time format
    strftime(buf, sizeof(buf), "%Y-%m-%d.%X", &tstruct);

    return buf;
}



class product
{
    int prno;
    char name[50];
    float price,qty,dis,tax;
public:
    void createpr()
    {
        cout<<endl<<"Enter the Product number"<<endl;
        cin>>prno;
        cout<<"Enter the Product name"<<endl;
        std::cin>>name;
        cout<<"Enter the Price of the product"<<endl;
        cin>>price;
        cout<<"Enter the Discount percentage"<<endl;
        cin>>dis;
        
    }
    void showpr()
    {

        cout<<"Product number: "<<prno<<endl;
        cout<<"Product name: "<<std::cout<<name<<endl;
        cout<<"Product price: "<<price<<endl;
        cout<<"Discount percentage: "<<dis<<endl;
    }
    int retprno()
    {
        return prno;
    }
    float retprice()
    {
        return price;
    }
    char* retname()
    {
        return name;
    }
    int retdis()
    {
        return dis;
    }
};
fstream fp;
product pr;
int writepr()
{	
    fp.open("SMBS.dat",ios::out|ios::app);
    pr.createpr();
    fp.write((char*)&pr,sizeof(product));
    fp.close();
	return 0;
}
int disp()
{
    cout<<"Display all the records: "<<endl;
    fp.open("SMBS.dat",ios::in|ios::out);
    while(fp.read((char*)&pr,sizeof(product)))
    {
        pr.showpr();
    }
    fp.close();
    return 0;
}
int dispsp()
{
    int flag=0,n;
    cout<<"Enter the product number: "<<endl;
    cin>>n;
    fp.open("SMBS.dat",ios::in|ios::out);
    while(fp.read((char*)&pr,sizeof(product)))
    {
        if(pr.retprno()==n)
        {
            pr.showpr();
            flag=1;
        }
    }
    fp.close();
    if(flag==0)
    {
        cout<<"Record does not exist"<<endl;
    }
    return 0;
}
int modifypr()
{
    int no,found=0;
    system("cls");
    cout<<"Enter the product number:"<<endl;
    cin>>no;
    fp.open("SMBS.dat",ios::in|ios::out);
    while(fp.read((char*)&pr,sizeof(product))&&found==0)
    {
       if(pr.retprno()==no)
       {
           pr.showpr();
           cout<<"Enter the new details of the product:"<<endl;
           pr.createpr();
           int long long pos=-1*sizeof(pr);
           fp.seekp(pos,ios::cur);
           fp.write((char*)&pr,sizeof(product));
           cout<<"The details of the product has been modified"<<endl;
           found=1;

       }
    }
    fp.close();
    if(found==0)
    {
        cout<<"Record not found"<<endl;
    }
    return 0;
}
int deletepr()
{
    int num;
    system("cls");
    cout<<"Enter the product number of the product you want to delete"<<endl;
    cin>>num;
    fp.open("SMBS.dat",ios::in|ios::out);
    fstream fp2;
    fp2.open("Temporary.dat",ios::out);
    fp.seekg(0,ios::beg);
    while(fp.read((char*)&pr,sizeof(product)))
    {
        if(pr.retprno()!=num)
        {
            fp2.write((char*)&pr,sizeof(product));
        }
    }
    fp2.close();
    fp.close();
    remove("SMBS.dat");
    rename("Temporary.dat","SMBS.dat");
    cout<<"The record of the product has been deleted"<<endl;
    return 0;
}
int menu()
{
    system("cls");
    fp.open("SMBS.dat",ios::in);
    if(!fp)
    {
        cout<<"Error:The file cannot be opened, head over to the Admin menu to create a new file."<<endl;
        exit(0);
    }
    else
    cout<<"Product Menu:"<<endl;
    cout<<"---------------------------------------------"<<endl;
    cout<<"Product number:\t\tName:\t\tPrice:"<<endl;
    cout<<"---------------------------------------------"<<endl;
    while(fp.read((char*)&pr,sizeof(product)))
    {
        cout<<"\t"<<pr.retprno()<<"\t\t"<<pr.retname()<<"\t\t"<<pr.retprice()<<endl;
    }
    fp.close();
    return 0;
}
int placeorder()
{
    system("cls");
    int order[50],quan[50],c=0;
    float amt,damt,total=0;
    char ch='Y';
    menu();
    cout<<"\n\n\n\n---------------------------------------------";
    cout<<"\n-Place your order-"<<endl;
    cout<<"---------------------------------------------"<<endl;
    do
    {
        cout<<"Enter the product number:"<<endl;
        cin>>order[c];
        cout<<"Enter the quantity:"<<endl;
        cin>>quan[c];
        c++;
        cout<<"Do want to order another product? (Y/N):"<<endl;
        cin>>ch;
    }while(ch=='y'||ch=='Y');
    cout<<"\n-----------------------------------------------------------------";
    cout<<"\n|                          Invoice                              |";
    cout<<"\n-----------------------------------------------------------------";
    cout<<"\n|--------------------"<<currentdatetime()<<"------------------------|";
    cout<<"\n-----------------------------------------------------------------";
    cout<<"\n|Product Name | Quantity | Price | Amount | Amount After discount|";
    cout<<"\n------------------------------------------------------------------";
    for(int x=0;x<=c;x++)
    {
        fp.open("SMBS.dat",ios::in);
        fp.read((char*)&pr,sizeof(product));
        while(!fp.eof())
        {
            if(pr.retprno()==order[x])
            {
                amt=pr.retprice()*quan[x];
                damt=amt-(amt*pr.retdis()/100);
                cout<<"\n"<<"  "<<pr.retname()<<"\t    "<<quan[x]<<"\t     "<<pr.retprice()<<"    "<<amt<<"\t  "<<damt;
                total=total+damt;
                
            }
            fp.read((char*)&pr,sizeof(product));\
            
		}
        fp.close();
    }
    cout<<"\n\n\t\t\t\t\tTotal:"<<total;
    system("notepad /p SMBS.dat");
    return 0;
}
int into()
{
    cout<<"\t\t\t-----------------------Billing Management System-----------------------"<<endl;
    cout<<"\n\t\t\t\t\tMade by: Vraj Rajan, Jay Kansara, Dhanya Patel"<<endl;
    cout<<currentdatetime()<<endl;
        {
            fordelay(100000000);
            	cout<<". ";
        }
    
    return 0;
}
int admin()
{
    system("cls");
    char ch2;
    relogin:
   
    char pass[50],password[50]="admin";
    cout<<"\n \t\t\t\t\t\tAdmin Login Page";
    cout<<"\n\n\n \t\t\t\t\tEnter Administrator Password"<<endl;
    cin>>pass;
    if(strcmp(pass,password)==0)
    {
    	cout<<"\n Successfully login";
    	goto login;
	}
	else 
		cout<<"\nWrong Password!!!!"<<endl;
		system("pause");
		system("cls");
		goto relogin;
	login:
	system("cls");
    cout<<"\n\t\t\t-----------------------Billing Management System-----------------------"<<endl;
    
    cout<<"\n\n\t\t\t\t\t\tAdministration menu:"<<endl;
    cout<<"\t\t\t\t1.Create a product."<<endl;
    cout<<"\t\t\t\t2.Modify a product"<<endl;
    cout<<"\t\t\t\t3.Delete a product."<<endl;
    cout<<"\t\t\t\t4.View product menu."<<endl;
    cout<<"\t\t\t\t5.Back to main menu()."<<endl;
    cout<<"\t\t\t\tEnter your choice:";
    ch2=getche();
    fordelay(100);
    switch(ch2)
    {
    case '1':
        {
            writepr();
            break;
        }
    case '2':
        {
           modifypr();
           break;
        }
    case '3':
        {
            deletepr();
            break;
        }
    case '4':
        {
            menu();
            getch();
        }
    case '5':
        {
            break;
        }
        default: cout<<"\a";admin();
    }
    return 0;
}
int start(){
	char ch;
	do
    {
		cout<<"\t\t\t--------------------------Billing Management System--------------------------"<<endl;
        cout<<"\n\n\t\t\t\t\tWelcome to The Billing System Application"<<endl;
        cout<<"\n\n\t\t\t\t\t\t\tMain Menu:"<<endl;
        cout<<"\n\t\t\t\t\t1.Customer"<<endl;
        cout<<"\t\t\t\t\t2.Administrator"<<endl;
        cout<<"\t\t\t\t\t3.Exit"<<endl;
        cout<<"\t\t\t\t\tEnter your choice:";
        
        ch=getche();
        fordelay(100);
        switch(ch)
        {
        case '1':
            {
                placeorder();
                getch();
                break;
            }
        case '2':
            {
                admin();
                break;
            }
        case '3':
            {
                exit(0);
            }
            default:cout<<"\a";
        }
        system("cls");
    }while(ch!=3);
}
void passwords(){
char pass[100],password[100]="User";
    int i=0;
    cout<<"\n\t\t\t\t\t User Login ";
    cout<<"\n\n\n\n\n\t\t\t\t Enter the password to login:";
    cin>>pass;
   
    if(strcmp(pass,password)==0)
        {	
			cout<<"\n\nPassword Match!\nLOADING";
        	for(i=0;i<=6;i++)
        {
            fordelay(100000000);
            	cout<<". ";
        }
        	cout<<"\n";
            system("pause");
			system("cls");
            into();     
        }
    else
        {   
			cout<<"\n\nWrong password!!\a\a\a";
            login_try:
            cout<<"\nEnter 1 to try again and 0 to exit:";
            cin>>main_exit;
            if (main_exit==1)
                    {
                        system("cls");
                        passwords();
                    }

            else if (main_exit==0)
                    {
                    	system("cls");
						exit(0);	                    
					}
            else
                    {
						cout<<"\nInvalid!";
                    	fordelay(100);
                    	system("cls");
                    	goto login_try;
					}

        }
}
int main()
{
    passwords();
    system("cls");
    into();
    system("cls");
    start();
    
    return 0;
}




