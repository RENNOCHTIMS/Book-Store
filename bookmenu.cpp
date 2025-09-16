/*
Name: Conner Smith
Section: 04
Date: 10/24
*/
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
// #include "book.h"
#include "store.h"

using namespace std;

//the menu (added 'c')
void Menu()
{
  cout << "\n";
  cout << "A:    Add a book to inventory\n";
  cout << "F:    Find a book from inventory\n";
  cout << "S:    Sell a book\n";
  cout << "D:    Display the inventory list\n";
  cout << "G:    Genre Summary\n";
  cout << "M:    Show this Menu\n";
  cout << "C:    Cash in register\n";
  cout << "O:    Sort the inventory\n";
  cout << "X:    Exit the program\n";
}
//passes a Store as parameter
void addBook(Store& storeOne)
{
  char title[31];
  char author[21];
  char g = 'F';                           //initialization
  Genre genre;                            //only scoped in this function**
  double p = 0;

  cout << "\nTitle: ";
  cin.ignore();                           //flush the buffer
  cin.getline(title, 31);                 //type title
  cout << "\nAuthor: ";
  cin.getline(author, 21);                //type the author
  cout << "\nGenre: ";
  cin >> g;                               //take 'g' as charater
    if(g == 'f' || g == 'F')              //if/else to make uppercase
      g = 'F';
    else if(g == 'm' || g == 'M')
      g = 'M';
    else if(g == 's' || g == 'S')
      g = 'S';
    else if(g == 'c' || g == 'C')
      g = 'C';
    else
      cout << "Invalid Genre type...\n";  //if user types something different
    switch(g)                             //switch to set Genre from char
    {
      case 'F':
        genre = FICTION;                  //this works b/c I sent a store in
        break;
      case 'M':
        genre = MYSTERY;
        break;
      case 'S':
        genre = SCIFI;
        break;
      case 'C':
        genre = COMPUTER;
        break;
    }
    cout << "\nPrice: ";
    cin >> p;

    Book bookOne;                           //make book to "Set"
    bookOne.Set(title, author, genre, p);   //pass it to Book
    storeOne.Insert(bookOne);               //then pass it to Store
}
void Sort(Store& storeOne)
{
  cout << "Would you like to sort by (T)itle or (A)uthor?\n";
  char input;
  cin >> input;
  switch(input)
  {
    case 't':
    case 'T':
      storeOne.BubbleSortT();
      break;
    case 'a':
    case 'A':
      storeOne.BubbleSortA();
      break;
  }
}

int main()
{
  Store storeOne;                           //Store constructor
  char choice;                              //for input on menu
  char g;                                   //Genre input
  char t[31];                               //character array (title)
  char a[21];                               //(author)



    cout << "How much money is in the store's cash register?\n>";
    double amount;
    cin >> amount;
    storeOne.setCash(amount);               //passes to Store & saves private
    Menu();

do
{
  cout << "> ";                             // > input
  cin >> choice;
    switch(choice)                          //switch for menu
    {
      //add a book
      case 'a':
      case 'A':
      {
        addBook(storeOne);                  //menu function,
        break;                              //passing Store for access
      }
      //find a book
      case 'f':
      case 'F':
      {
        cout << "\nWhat book/author are you looking for? >";
        cin.ignore();                       //clear buffer
        cin.getline(t, 31);                 //take in title
        storeOne.LookUp(t);                 //pass to store and check if title
                                                                     //matches
        if(storeOne.LookUp(t) != -1)        //if it found the title, print it
        {
          storeOne.Print(t);
        }
        else if(storeOne.LookUp(t) == -1)   //if it doesnt match,look @ author
        {
          storeOne.LookUpAuthor(t);
        }

        break;
      }
      //sell a Book
      case 's':
      case 'S':
      {

        cout << "Type the title of the book you want to purchase: ";
        cin.ignore();                       //clear buffer
        cin.getline(t, 31);                 //type title
        storeOne.LookUp(t);                 //pass it to store to search
        if(storeOne.LookUp(t) != -1)        //if match..
          storeOne.Sell(t);                 //pass to Store Sell function
        else
          cout << "That book was not found in our directory.\n";
        break;
      }
      //display this store inventory
      case 'd':
      case 'D':
      {
        storeOne.Show();                    //pass to Store Show function
        break;
      }
      //search a genre
      case 'g':
      case 'G':
      {
        cout << "\nType a Genre: (F)iction, (M)ystery, (S)cifi, (C)omputer > ";
        cin >> g;                           //character
        storeOne.SearchGenre(g);            //pass that char to Store...
        break;                              //...search function
      }
      //display the menu
      case 'm':
      case 'M':
      {
        Menu();                             //main function, defined here
        break;
      }
      //display the amount of cash in the register without quitting
      case 'c':
      case 'C':
      {
        cout << "The register is at: ";
        cout << storeOne.GetCash() << "\n";  //display amount(pass to Store)
        break;
      }
      case 'o':
      case 'O':
      {
        Sort(storeOne);
      }
   }
}while(choice != 'x' && choice != 'X');      //if user types x, quit

storeOne.Show();                             //show all books in inventory
cout << "\nTotal number of books: ";
cout << storeOne.GetCurrentSize();           //display numBooks

cout << "\nThe money left in register is: ";
cout << storeOne.GetCash();                  //display cashAmount
cout << "\n";
return 0;
}
