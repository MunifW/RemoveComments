/*
 * CSc103 Project 4: uncommenting C/C++
 * See readme.html for details.
 * Please list all references you made use of in order to complete the
 * assignment: your classmates, websites, etc.  Aside from the lecture notes
 * and the book, please list everything.  And remember- citing a source does
 * NOT mean it is okay to COPY THAT SOURCE.  What you submit here **MUST BE
 * YOUR OWN WORK**.
 * References: I used dot lauguage documentation to understand how to upload my graphfiz to the svg
 *
 *
 * Finally, please indicate approximately how many hours you spent on this:
 * #hours: 8hrs, and of those 8hrs 4 came from going to Skeith's office hrs to ask questions about the project
 */
enum state{
	normal,
	slash,
	doubleSlash,
	doubleQ,
	star,
	secondstar,
	singleQ

};
#include <cstdio> // printf and friends
// strings might help if you want to do a nice job removing whitespace
#include <string>
#include <iostream>
using std::string;
using namespace std;

// I worked on this project with Stephan Pierre, Jeremias Batista Rivera, and David Gonzalez-Cesar

int main()
{
	state s = normal;
	char c;

	while(scanf("%c",&c) > 0){
		switch (s) 
		{
			case normal:
				if (s == normal)
				{
					if(c == '/') // I am telling the token to go to be in the slash state
					{ 
						s = slash;
					}
					else if(c == '"') // I am telling the token to go to the double quotation state
					{ 
						s = doubleQ;
						cout << c;
					}	
					else if(c == '\'')
					{
						s = singleQ;
						cout << c;
					}
					else
					{
						cout << c;
					}
				}
				break; // This is to leave the case of normal state
		
			case slash:
				if(s == slash)
				{
					if(c == '/')
					{
						s = doubleSlash;
					}
					else if(c == '*')
					{
						s = star;
					}
					else
					{
						cout << '/' << c; // dont forget the slash that was left behind that got you access into this slash staate and it was not a comment for example when WES said division operator
					}
				}
				break;

			case doubleSlash:
				if(s == doubleSlash)
				{
					if(c == '\n') // the end of a // comment means that you are only on one line so seeing a new line would signify the end of that comment
					{ 
						s = normal;
						cout << c;
					}
				}
				break;

			case star:
				if(s == star)
				{
					if(c == '*') // after encoutering a slash then you ran into a star then you ran into another star so you know for sure you are in a comment
					{ 
						s = secondstar;
					}
				}
				break;
			
			case secondstar:
				if(s == secondstar) // this guarentees you are in a commment so the a slash at the end would then send the token back to the normal state
				{ 
					if(c == '/')
					{
						s = normal;
					}
					else if(c != '*') // This is to make sure if i didn't see a star then the state needs to go back to star since for multi line comments it is /* */ so if i do not see that second star we place the star token in the star state
					{
						s = star;
					}
				}
				break;

			case doubleQ:
				if(s == doubleQ)
				{
					cout << c;
					if(c == '"') // This to read the charatcters that are between the qutations until you read the end of the qutations
					{ 
						s = normal;
					} 
					
				}
				break;

			case singleQ:
				if(s == singleQ)
				{
					cout << c;
					if(c == '\'')
					{
						s = normal; // this is simlar to doubleQ at the start in the normal token i print the first ' then in the token of singleQ i print the charcters inside the ' and then if i run into another ' then that is the end of the string
					}
				}
			} 
		}
	
	return 0;
}
