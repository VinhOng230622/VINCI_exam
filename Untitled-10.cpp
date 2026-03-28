#include <iostream>
#include <vector>

using namespace std;

class Book
{
	private :
		string _id;
		string _title;
		string _author;
		int _year;

	public: 
		Book(string id, string title, string author, int year): _id(id), _title(title), _author(author), _year(year) {};

		Book()
		{
			this -> _id = _id ;
			this -> _title = _title;
			this -> _author = _author;
			this -> _year = _year;
		}

		string getID()
		{
			return _id;
		}
		void display()
		{
			cout<< "Mã sách : "<< _id<< "\t || Tên sách : "<<_title << "\t || Tác giả : "<<_author<<"\t Năm xuất bản : "<<_year<<"\n"<<endl;
		}
};



class Library_1
{
	public : 
		vector<Book*> book1;
		Book* book2 = nullptr;

		

		void addbook(string id, string title, string author, int year) 
		{
				book2 = new Book(id,title,author,year);
				book1.push_back(book2);
		}

		void displayList()
		{
			cout<<"Danh sách thư viện : \n"<<endl;
			for(Book* b : book1)
			{
				b-> display();
			}
		}

		void finding(string id)
		{
			for(Book* b: book1)
			{
				if(b->getID() == id)
				{
					b->display();
				}

			}
		}

};

int main()

{
	Library_1 TDTlib;

	TDTlib.addbook("220021","Hoa nở dọc chiến hào", "Xuân Quỳnh", 1965);
	TDTlib.addbook("210022","Chiến tranh và hòa bình","Lev Tolstoy", 1820);
	TDTlib.addbook("210019","Bàn về chiến tranh","Carl Von Clausewirtz",1814);

	TDTlib.displayList();

	TDTlib.finding("220021");
}