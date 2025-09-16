/*
Name: Conner Smith
Section: 04
Date: 10/24
*/
#ifndef BOOK_H
#define BOOK_H

enum Genre { FICTION, MYSTERY, SCIFI, COMPUTER };

class Book
{
public:
    // Constructor
    Book();

    // Setters
    void Set(const char* t, const char* a, Genre g, double p);

    // Getters
    const char* GetTitle() const;
    const char* GetAuthor() const;
    Genre GetGenre() const;
    double GetPrice() const;

    // Display book info
    void Display() const;

private:
    char title[31];   // book title (30 chars + null)
    char author[21];  // author name (20 chars + null)
    Genre type;       // book genre
    double price;     // book price
};

#endif