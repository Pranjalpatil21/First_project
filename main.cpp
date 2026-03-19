#include<iostream>
#include <fstream>
#include <cstdio>//for renaming and deleting 
#include <cctype>
using namespace std;
void addstudent()
{
    int n;
    int roll;
    string name;
    float marks;
    //opening text file in read mode
    ofstream fout("data.txt" , ios::app);
    if(!fout)
    {
        cout<<"Error!";
    }
    else
    {
        cout<<"Enter number of students : ";
        cin>>n;
        for(int i = 0; i < n; i++)
        {
            cout<<"Enter roll number: ";
            cin>>roll;
            fout<<"Roll number : "<<roll<<endl;
            cin.ignore();
            cout<<"Enter your name : ";
            getline(cin , name);
            fout<<"Name : "<<name<<endl;

            cout<<"Enter your marks : ";
            cin>>marks;
            fout<<"Marks : "<<marks<<endl;
            fout<<"--------------------\n";
        }
        cout<<"Information added successfully!";
        fout.close();
    }
}
void display()
{
    string line;
    //openeing file in read mode
    ifstream fin("data.txt");

    if(!fin)
    {
        cout<<"Error!";
    }
    else
    {
        while(getline(fin , line))
        {
            cout<<line<<endl;
        }
    }
    fin.close();
}
void search_student()
{
    string line,prevline = "",roll;
    bool found = false;
    cout<<"Enter roll number : ";
    cin>>roll;

    string searchline = "Roll number : " + roll;

    //openeing file in read mode 
    ifstream file("data.txt");

    if(!file)
    {
        cout<<"Error!";
    }
    else
    {
        while(getline(file,line))
        {
            if(searchline == line)
            {
                cout<<prevline<<endl;//printing student number line
                cout<<line<<endl;//printing actual line

                getline(file,line);
                cout<<line<<endl;//printing line containing name

                getline(file,line);
                cout<<line<<endl;//printing line containing marks
                found = true;
                break;
            }
            prevline = line;
        }
        if(!found)
        {
            cout<<"Student not found!";
        }
    }
    file.close();
}
void update_student()
{
    string line,name,roll;
    float marks;
    bool updated = false;
    cout<<"Enter roll number : ";
    cin>>roll;

    string searchline = "Roll number : " + roll;

    //open original file in read mode
    ifstream fin("data.txt");
    //opening a temporary file in write mode
    ofstream fout("temp.txt");

    string prevline = "";

    if(!fin || !fout)
    {
        cout<<"Error!";
    }
    else
    {
        while(getline(fin , line))
        {
            if(line == searchline)
            {
                fout<<prevline<<endl;
                fout<<line<<endl;
                cin.ignore();
                //new name
                cout<<"Enter updated name: ";
                getline(cin,name);
                fout<<"Name : "<<name<<endl;
                //updated marks
                cout<<"Enter updated marks : ";
                cin>>marks;
                fout<<"Marks : "<<marks<<endl;
                fout<<"--------------------\n";

                getline(fin,line);//skips old name
                getline(fin,line);//skips old marks
                updated = true;
            }
            else
            {
                if (!prevline.empty())
                fout << prevline << endl;
                prevline = line;
            }
            if(!prevline.empty())
              fout << prevline << endl;
        }
        fin.close();
        fout.close();
        if(updated)
        {
            remove("data.txt");
            rename("temp.txt" , "data.txt");
        }
        else
        {
            remove("temp.txt");
        }
    }
}
void delete_student()
{
    string roll;
    bool deleted = false;
    string line,prevline = "";
    cout<<"Enter roll number : ";
    cin>>roll;

    //open original file in read mode
    ifstream fin("data.txt");
    //open temporary file in write mode
    ofstream fout("temp.txt");

    string searchline = "Roll number : " + roll;
    if(!fin || !fout)
    {
        cout<<"Error!";
    }
    else
    {
        while(getline(fin,line))
        {
            if(line == searchline)
            {
                getline(fin,line);//skips writing roll number line
                getline(fin,line);//skips writing name
                getline(fin,line);//skips writing marks line
                getline(fin,line);//skips separator line
                deleted = true;
            }
            else
            {
            if(!prevline.empty())
            fout << prevline << endl;
            prevline = line;
            }

        }
        if(!prevline.empty())
          fout << prevline << endl;

        fout.close();
        fin.close();

        if(deleted)
        {
            remove("data.txt");
            rename("temp.txt" , "data.txt");
        }
        else
        {
            remove("temp.txt");
        }
    }
}
int main()
{
    int choice ;

    do
    {
        cout<<"------Menu------\n";
        cout<<"1. Add Students \n2. Display all Students \n3. Search Student \n4. Update Student information \n5. Delete Student \n6. Exit\n";
        cout<<"Enter your choice : \n";
        cin>>choice;
        
        switch(choice)
        {
            case 1:
            {
                addstudent();
                break;
            }
            case 2:
            {
                display();
                break;
            }
            case 3: 
            {
                search_student();
                break;
            }
            case 4:
            {
                update_student();
                break;
            }
            case 5:
            {
                delete_student();
                break;
            }
            default:
            {
                cout<<"Invalid!";
            }

        }
        
    }while(choice != 6);
    
    return 0;
}