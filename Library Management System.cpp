#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cassert>
class Book {
private:
    int id;
    std::string title;
    std::string author;
    bool isBorrowed;
public:
    Book(int id, std::string title, std::string author)
        : id(id), title(title), author(author), isBorrowed(false) {}
    
    int getId() const { return id; }
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    bool getIsBorrowed() const { return isBorrowed; }

    void borrowBook() { isBorrowed = true; }
    void returnBook() { isBorrowed = false; }
};
class User {
private:
    int id;
    std::string name;
    std::vector<int> borrowedBooks;
public:
    User(int id, std::string name) : id(id), name(name) {}

    int getId() const { return id; }
    std::string getName() const { return name; }
    const std::vector<int>& getBorrowedBooks() const { return borrowedBooks; }

    void borrowBook(int bookId) { borrowedBooks.push_back(bookId); }
    void returnBook(int bookId) {
    	std::vector<int>::iterator it;
    	it=std::remove(borrowedBooks.begin(),borrowedBooks.end(),
    bookId);
        borrowedBooks.erase(it, borrowedBooks.end());
    }
    bool hasBook(int bookId) {
        return std::find(borrowedBooks.begin(), borrowedBooks.end(), bookId) != borrowedBooks.end();
    }
};
class Library {
private:
    std::vector<Book> books;
    std::vector<int>borrowedBooks;
    std::vector<User>users;
public:
	//Book operations
	
    Book*getBookById(int bookId);		
   	bool removeBook(int bookId);
   	bool addBook(Book book);
   	//user operations
   	bool addUser(const User&User);
   	User*getUserById(int userId);
   	//Borrow|Return
   	bool borrowBook(int userId,int bookId);
   	bool returnBook(int userId,int bookId);
   	std::vector<Book*>searchBooksByAuthor(const std::string&author);
};
    bool Library::addBook(Book book){
	if(getBookById(book.getId()) !=NULL)
	return false;
	books.push_back(book);
	return true;
}
    bool Library::removeBook(int bookId) {
         bool found =false;
         for(std::vector<Book>::iterator it=books.begin();it!=books.end();){
         if(it->getId()==bookId){
         	it=books.erase(it);
         	found=true;
		 }else{
		 	++it;
		 }
	}
	return found;
}
    Book* Library::getBookById(int bookId) {
        for (std::vector<Book>::iterator it=books.begin();it!=books.end();++it){
        	Book&book=*it;
        	if(it->getId()==bookId)
        	return&(*it);
		}
        return NULL;
    }
    std::vector<Book*>Library::searchBooksByAuthor(const std::string& author) {
        std::vector<Book*> result;
        for(std::vector<Book>::iterator it=books.begin();it!=books.end();++it){
         if (it->getAuthor().find(author) != std::string::npos){
          result.push_back(&(*it));	
		 }
           
        }
        return result;
    }
    bool Library::addUser(const User& user){
        if (getUserById(user.getId())!=NULL)
		 return false;
        users.push_back(user);
        return true;
    }
    User*Library::getUserById(int userId) {
        for (std::vector<User>::iterator it=users.begin();it!=users.end();++it){
        	if(it->getId()==userId)
        	return&(*it);
		} 
		return NULL;
	}
    // Borrow/Return
    bool Library::borrowBook(int userId, int bookId) {
        User* user =getUserById(userId);
        Book* book = getBookById(bookId);
        if(!user || !book) return false;
        if(book->getIsBorrowed()) return false;
        book->borrowBook();
        user->borrowBook(bookId);
        return true;
    }
    bool Library::returnBook(int userId, int bookId) {
        User* user = getUserById(userId);
        Book* book = getBookById(bookId);
        if(!user || !book) return false;
        if(!book->getIsBorrowed() || !user->hasBook(bookId)) return false;
        book->returnBook();
        user->returnBook(bookId);
        return true;
    }
 //Test Cases
void testLibrary() {
    Library lib;
// Add users
    assert(lib.addUser(User(1, "Alice")));
    assert(lib.addUser(User(2, "Bob")));
// Negative: Duplicate user ID
    assert(!lib.addUser(User(1, "Another Alice")));
// Add books
    assert(lib.addBook(Book(101, "C++ Primer", "Stanley B. Lippman")));
    assert(lib.addBook(Book(102, "Clean Code", "Robert C. Martin")));
    assert(lib.addBook(Book(103, "The Pragmatic Programmer", "Andy Hunt")));
// Negative: Duplicate book ID
    assert(!lib.addBook(Book(101, "C++ Primer Second Copy", "Stanley B. Lippman")));
// Search books
   // assert(lib.searchBooksByTitle("C++").size() == 1);
    assert(lib.searchBooksByAuthor("Martin").size() == 1);
   // assert(lib.searchBooksByTitle("Unknown").empty());
// Borrow books (positive)
    assert(lib.borrowBook(1, 101)); // Alice borrows C++ Primer
    assert(lib.borrowBook(2, 102)); // Bob borrows Clean Code
// Negative: Book already borrowed
    assert(!lib.borrowBook(2, 101));
// Negative: Book does not exist
    assert(!lib.borrowBook(1, 999));
// Negative: User does not exist
    assert(!lib.borrowBook(999, 102));
// Return books (positive)
    assert(lib.returnBook(1, 101)); // Alice returns C++ Primer
// Negative: Returning not-borrowed
    assert(!lib.returnBook(1, 101));
// Negative: Book not borrowed by user
    assert(!lib.returnBook(1, 102));
// Negative: Book/user does not exist
    assert(!lib.returnBook(999, 103));
    assert(!lib.returnBook(1, 999));
// Remove book (positive)
    assert(lib.removeBook(103));
// Remove book (negative)
    assert(!lib.removeBook(999));
}
int main() {
    testLibrary();
    std::cout << "All test cases passed.\n";
    return 0;
}
