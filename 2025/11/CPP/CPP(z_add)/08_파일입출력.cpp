/*
// C언어 : fopen, fclose

//-----------------------------------------------------------------------
// C++ 언어 : ifstream (Input File Stream)  =  파일 읽기
//            ifstream = file -> program

// 헤더파일 
#include <fstream>

// 1. 오픈 함수
void open(const char* filename, ios_base::openmode mode = ios_base::in);
void open(const string& filename, ios_base::openmode mode = ios_base::in);

ios_base::in = read 목적으로 open 할것이다.
ios_base::out = Write 목적으로 open 할것이다.
ios_base::binary = 바이너리 목적으로 open 할것이다.

// 2. 열렸는지 확인하는 함수
bool is_open() const;

// 3. 파일을 닫는 함수
void close();

// 4. char 하나씩 파일에서 프로그램으로 읽어오는 Get 함수.
istream& get(char& c);

// 5. 한줄씩 읽어오는 함수
stream& getline(char* str, streamsize len);

// 6. 파일의 끝을 알려주는 함수
bool eof() const;
파일의 끝을 만나게 되면 true를 반환한다.
*/

/*
////////////////////////////////////////////////////////////////
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
	ifstream readfile;					//	읽을 목적의 파일 선언
	readfile.open("words.txt");			//	파일 열기
	if (readfile.is_open())				//	파일이 열렸는지 확인.
	{
		while (!readfile.eof())			//	파일 끝까지 읽었는지 확인.
		{
			//// 1. istream의 getline
			//char arr[256];
			//readfile.getline(arr, 256);	//	한줄씩 읽어오기.
			//cout << arr << endl;

			// 2. string  ( std::getline 함수 )
			string str;
			getline(readfile, str);		//	한줄씩 읽어오기.
			cout << str << endl;
		}
	}

	readfile.close();					//	파일 닫기.

	return 0;
}
*/

/*
//-----------------------------------------------------------------------
// C++ 언어 : ofstream (Output File Stream)  =  파일 쓰기
//            ofstream = program -> file

// 헤더파일 
#include <fstream>

// 1. 오픈 함수
void open(const char* filename, ios_base::openmode mode = ios_base::in);
void open(const string& filename, ios_base::openmode mode = ios_base::in);

ios_base::in = read 목적으로 open 할것이다.
ios_base::out = Write 목적으로 open 할것이다.
ios_base::binary = 바이너리 목적으로 open 할것이다.

// 2. 열렸는지 확인하는 함수
bool is_open() const;

// 3. 파일을 닫는 함수
void close();

// 4. 파일에 Write 하는 함수
ostream& write(const char* str, streamsize len);

// 5. 파일의 끝을 알려주는 함수
bool eof() const;
파일의 끝을 만나게 되면 true를 반환한다.
*/

/*
////////////////////////////////////////////////////////////////
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
	ofstream WriteFile;					//	저장할 목적의 파일 선언
	WriteFile.open("write.txt");		//	파일 열기 (파일이 없으면 만들어짐)

	//// 1. char[] 문자열 쓰기
	//char arr[10] = "WwWwW";				//	"WwWwW\0"
	//WriteFile.write(arr, 9);

	// 2. string 문자열 쓰기
	string str = "Good good";
	WriteFile.write(str.c_str(), str.size());

	// str.c_str() : C++ string -> const char* 로 변환해주는 함수!!

	WriteFile.close();					//	파일 닫기.

	return 0;
}
*/

//-----------------------------------------------------------------------
//  종합 ( I + O )

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

int main()
{
	// 기본 단어.
	vector<string> words = { "abcde", "fghij" , "klmno", "pqrst", "uvwxyz" };
	int len = words.size();

	// int len = (int)words.size();  // 기본 변환
	// int len = static_cast<int>(words.size());	//	정적변환. --> (타입캐스트 연산자는) 나중에..

	ifstream readFromFile("words2.txt");

	// 파일이 열렸는지 확인
	if(readFromFile.is_open())
	{
		// --> 파일이 존재!!

		words.clear();			//	예제 단어들을 삭제한다.

		while (!readFromFile.eof())			//	파일 끝까지 읽었는지 확인.
		{
			//// 1. istream의 getline
			//char arr[256];
			//readfile.getline(arr, 256);	//	한줄씩 읽어오기.
			//cout << arr << endl;

			// 2. string  ( std::getline 함수 )
			string str;
			getline(readFromFile, str);		//	한줄씩 읽어오기.
			cout << str << endl;

			words.push_back(str);			//	읽어온 단어 저장!!  이것을 사용!!
		}

		readFromFile.close();				//	파일 닫기.
	}
	// 파일이 없으면? 새로 만들어 주자.
	else
	{
		// --> 파일이 없음!!? 새로 만들어 주자.
		ofstream writeToFile;
		writeToFile.open("words2.txt");		//	파일이 없으니 생성!!

		for (int i = 0; i < len; i++)
		{
			string temp = words[i];

			if (i != len - 1)
			{
				temp += "\n";				//	마지막 단어 빼고 엔터 넣어주기.
			}

			writeToFile.write(temp.c_str(), temp.size());
		}

		writeToFile.close();				//	파일 닫기.
	}

	return 0;
}