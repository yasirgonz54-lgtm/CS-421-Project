#include<iostream>
#include<fstream>
#include<string>
#include<map>
using namespace std;

/* INSTRUCTION:  Complete all ** parts.
   You may use any method to connect this file to scanner.cpp
   that you had written.  
  e.g. You can copy functions in scanner.cpp here.
   but the old main() function in scanner.cpp should be removed.
*/

//=====================================================
// File scanner.cpp written by: Group Number: 10 
//=====================================================

// --------- Two DFAs ---------------------------------
bool isvowel(char c)
{
  return (c=='a' || c=='e' || c=='i' || c=='o' || c=='u' ||
          c=='I' || c=='E');
}

bool isgroup_dwzyj(char c)
{
  return (c=='d' || c=='w' || c=='z' || c=='y' || c=='j');
}

bool isgroup_bghkmnpr(char c) //with n
{
  return (c=='b' || c=='g' || c=='h' || c=='k' || c=='m' ||
          c=='n' || c=='p' || c=='r');
}

bool isgroup_bghkmpr(char c) //without n
{
  return (c=='b' || c=='g' || c=='h' || c=='k' || c=='m' ||
          c=='p' || c=='r');
}

// WORD DFA 
// Done by: Carly Truong
bool word (string s)
{
  int state = 0;
  int charpos = 0;
  while (s[charpos] != '\0')
    {
      if (state == 0 && s[charpos] == 's') 
      {
        state = 1;
      }
      else if (state == 0 && s[charpos] == 't') 
      {
        state = 2;
      }
      else if (state == 0 && s[charpos] == 'c') 
      {
        state = 3;
      }
      else if (state == 0 && isgroup_dwzyj(s[charpos])) 
      {
        state = 4;
      }
      else if (state == 0 && isgroup_bghkmnpr(s[charpos])) 
      {
        state = 5;
      }
      else if (state == 0 && isvowel(s[charpos])) 
      {
        state = 6;
      }
      else if (state == 1 && isvowel(s[charpos])) 
      {
        state = 7;
      }
      else if (state == 1 && s[charpos] == 'h') 
      {
        state = 4;
      }
      else if (state == 2 && isvowel(s[charpos])) 
      {
        state = 7;
      }
      else if (state == 2 && s[charpos] == 's') 
      {
        state = 4;
      }
      else if (state == 3 && s[charpos] == 'h') 
      {
        state = 4;
      }
      else if (state == 4 && isvowel(s[charpos])) 
      {
        state = 7;
      }
      else if (state == 5 && isvowel(s[charpos])) 
      {
        state = 7;
      }
      else if (state == 5 && s[charpos] == 'y') 
      {
        state = 4;
      }
      else if (state == 6 && s[charpos] == 's') 
      {
        state = 1;
      }
      else if (state == 6 && isgroup_dwzyj(s[charpos])) 
      {
        state = 4;
      }
      else if (state == 6 && isgroup_bghkmpr(s[charpos])) 
      {
        state = 5;
      }
      else if (state == 6 && s[charpos] == 'c') 
      {
        state = 3;
      }
      else if (state == 6 && s[charpos] == 't') 
      {
        state = 2;
      }
      else if (state == 6 && s[charpos] == 'n') 
      {
        state = 8;
      }
      else if (state == 6 && isvowel(s[charpos])) 
      {
        state = 6;
      }
      else if (state == 7 && s[charpos] == 's') 
      {
        state = 1;
      }
      else if (state == 7 && s[charpos] == 't') 
      {
        state = 2;
      }
      else if (state == 7 && s[charpos] == 'c') 
      {
        state = 3;
      }
      else if (state == 7 && isgroup_dwzyj(s[charpos])) 
      {
        state = 4;
      }
      else if (state == 7 && isgroup_bghkmpr(s[charpos])) 
      {
        state = 5;
      }
      else if (state == 7 && s[charpos] == 'n') 
      {
        state = 8;
      }
      else if (state == 7 && isvowel(s[charpos])) 
      {
        state = 6;
      }
      else if (state == 8 && s[charpos] == 's') 
      {
        state = 1;
      }
      else if (state == 8 && s[charpos] == 't') 
      {
        state = 2;
      }
      else if (state == 8 && s[charpos] == 'c') 
      {
        state = 3;
      }
      else if (state == 8 && isgroup_dwzyj(s[charpos])) 
      {
        state = 4;
      }
      else if (state == 8 && isgroup_bghkmnpr(s[charpos])) 
      {
        state = 5;
      }
      else if (state == 8 && isvowel(s[charpos])) 
      {
        state = 7;
      }
      else 
      {
        return(false);
      }
      charpos++;
    }//end of while

  // where did I end up????
  if (state == 6 || state == 7 || state == 8)
    {
      return(true);  // end in a final state
    }
   else 
   {
     return(false);
   }
}

// PERIOD DFA 
// Done by: Carly Truong
bool period (string s)
{  
   int state = 0;
   int charpos = 0;
  while (s[charpos] != '\0')
    {
      if (state == 0 && s[charpos] == '.') 
      {
        state = 1;
      }
      else 
      {
        return(false);
      }
      charpos++;
    }//end of while

  if (state == 1)
    {
      return(true);  // end in a final state
    }
   else 
   {
     return(false);
   }
}

// ------ Three  Tables -------------------------------------

// TABLES Done by: Yasir Gonzalez

// ** Update the tokentype to be ERROR, WORD1, WORD2, PERIOD, EOFM, etc.
enum tokentype {ERROR,
  WORD1,
  WORD2,
  VERB,
  VERBNEG,
  VERBPAST,
  VERBPASTNEG,
  IS,
  WAS,
  OBJECT,
  SUBJECT, 
  DESTINATION,
  PRONOUN,
  CONNECTOR,
  PERIOD,
  EOFM};

// ** For the display names of tokens - must be in the same order as the tokentype.
string tokenName[30] = {"ERROR", 
  "WORD1",
  "WORD2",
  "VERB",
  "VERBNEG",
  "VERBPAST",
  "VERBPASTNEG",
  "IS",
  "WAS",
  "OBJECT",
  "SUBJECT",
  "DESTINATION",
  "PRONOUN",
  "CONNECTOR",
  "PERIOD",
  "EOFM"
}; 

// ** Need the reservedwords table to be set up here. 
// ** Do not require any file input for this. Hard code the table.
// ** Your scanner should work without any additional files.

map<string, tokentype> reservedWords ={//hardcodded map for words
  {"masu", VERB},
  {"masen", VERBNEG},
  {"mashita", VERBPAST},
  {"masendeshita", VERBPASTNEG},
  {"desu", IS},
  {"deshita", WAS},
  {"o", OBJECT},
  {"wa", SUBJECT},
  {"ni", DESTINATION},
  {"watashi", PRONOUN},
  {"anata", PRONOUN},
  {"kare", PRONOUN},
  {"kanojo", PRONOUN},
  {"sore", PRONOUN},
  {"mata", CONNECTOR},
  {"soshite", CONNECTOR},
  {"shikashi", CONNECTOR},
  {"dakara", CONNECTOR}
};
// ------------ Scanner and Driver ----------------------- 


// Scanner processes only one word each time it is called
// Gives back the token type and the word itself
// ** Done by: 
void scanner(tokentype& tt, string& w)
{
  cin >> w;
  // 1. If it is eofm, return right now.   
  if (w == "eofm"){
    tt = EOFM;
    return;
  }
  /*  
  2. Call the token functions (word and period) 
     one after another (if-then-else).
     Generate a lexical error message if both DFAs failed.
     Let the tokentype be ERROR in that case.
  */
  if (word(w)){
    if(reservedWords.find(w) != reservedWords.end()){
      tt = reservedWords[w];
    }
  /*
  3. If it was a word,
     check against the reservedwords list.
     If not reserved, tokentype is WORD1 or WORD2
     decided based on the last character.
*/
    else{
      char lastChar = w[w.length()-1];

      if(lastChar == 'I' || lastChar == 'E'){
        tt = WORD2;
      }
      else{
        tt = WORD1;
      }
    }
  }
/*
  4. Return the token type & string  (pass by reference)
  */
 else if(period(w)){//if PERIOD DFA accepts the string
  tt = PERIOD;
 }
 else{//String is not in neither DFA
  tt = ERROR;
  //cout << "Lexical error: " << w << endl;
 }
}//the end of scanner

//=================================================
// File parser.cpp written by Group Number: 10
//=================================================

// ----- Four Utility Functions and Globals -----------------------------------

// ** Need syntaxerror1 and syntaxerror2 functions (each takes 2 args)
//    to display syntax error messages as specified by me.  

// Type of error: Match fails, next token is not expect token_type.
// Done by: Yasir Gonzalez
void syntaxerror1(tokentype expected, string lexeme){
    cout << "SYNTAX ERROR: expected " << tokenName[expected] << " but found " << lexeme << endl;
    exit(1);
}

// Type of error: unexpected token, swtich default in parser function.
// Done by: Yasir Gonzalez
void syntaxerror2(string saved_lexeme, string parserFunction) {
    cout << "SYNTAX ERROR: unexpected " << saved_lexeme << " found in " << parserFunction << endl;
    exit(1);
}
// ** Need the updated match and next_token with 2 global vars
// saved_token and saved_lexeme

// Purpose: get the next token but only read a new one if there isnt one already waiting
// Done by: carly truong
tokentype next_token()
{
   if (!token_ready)// if there isnt a token already saved
   {
      scanner(saved_token, saved_lexeme);//read the next word
      token_ready = true; //a token is now saved
   }
   return saved_token;  
}  
// Purpose: check if current token matches what the grammar expects
// Done by: carly truong
bool match(tokentype expected) 
{
   if (next_token() == expected) //compare current token to the expected token
   {
      cout << "Matched " << tokenName[expected] << endl; //print success message
      token_ready = false; //mark token as used
      return true; //tokens match
   }
   else 
   {
      syntaxerror1(expected, saved_lexeme); //wrong token
      return false; //tokens do not match
   }
}

// ----- RDP functions - one per non-term -------------------

// ** Make each non-terminal into a function here
// ** Be sure to put the corresponding grammar rule above each function
// ** Be sure to put the name of the programmer above each function

// Grammar: 1  <story> -> <sentence> <story_prime>
// Done by: carly truong
void story(){
  cout << "Processing <story>" << endl;
  sentence(); //match the first <sentence>
  story_prime(); //match zero or more additional sentences
}

// Grammar: 1' <story_prime> -> <sentence> <story_prime> | epsilon
// Done by: carly truong
void story_prime()
{
   cout << "Processing <story_prime>" << endl;
   tokentype t = next_token();
   if (t == CONNECTOR || t == WORD1 || t == PRONOUN) // if the sentence starts with any of these tokens
   {
    sentence();
    story_prime(); //recurse to handle more sentences
  }
}

// Grammar: 2  <sentence> -> <connector> <noun> SUBJECT <after_subject>
// Done by: carly truong
void sentence(){
  cout << "Processing <sentence>" << endl;
  connector(); 
  noun(); //WORD1 or PRONOUN
  match(SUBJECT); 
  after_subject(); //the rest of the sentence
}

// Grammar: 3  <after_subject> -> <verb> <tense> PERIOD | <noun> <after_noun>
// Done by: carly truong
void after_subject()
{
   cout << "Processing <after_subject>" << endl;
   tokentype t = next_token();
   if (t == WORD2) //start of <verb>
   {         
      verb();
      tense();
      match(PERIOD);
   }
   else if (t == WORD1 || t == PRONOUN) // start of <noun>
   { 
      noun();
      after_noun();
   }
   else 
   {
      syntaxerror2(saved_lexeme, "after_subject");
   }
}

// Grammar: 4  <after_noun> -> <be> PERIOD | DESTINATION <verb> <tense> PERIOD | OBJECT <after_object>
// Done by: Preston Hizon
void after_noun()
{
   cout << "Processing <after_noun>" << endl;
   tokentype t = next_token();
   if (t == IS || t == WAS) //start of <be>
   {         
      be();
      match(PERIOD);
   }
   else if (t == DESTINATION) // start of DESTINATION
   { 
      match(DESTINATION);
      verb();
      tense();
      match(PERIOD);
   }
   else if (t == OBJECT) // start of OBJECT
   { 
      match(OBJECT);
      after_object();
   }
   else 
   {
      syntaxerror2(saved_lexeme, "after_noun");
   }
}
// Grammar: 5  <after_object> -> <verb> <tense> PERIOD | <noun> DESTINATION <verb> <tense> PERIOD
// Done by: Preston Hizon
void after_object()
{
   cout << "Processing <after_object>" << endl;
   tokentype t = next_token();
   if (t == WORD2) //start of <verb>
   {         
      verb();
      tense();
      match(PERIOD);
   }
   else if (t == WORD1 || t == PRONOUN) // start of <noun>
   { 
      noun();
      match(DESTINATION);
      verb();
      tense();
      match(PERIOD);
   }
   else 
   {
      syntaxerror2(saved_lexeme, "after_object");
   }
}
// Grammar: 6  <connector> -> CONNECTOR | epsilon
// Done by: Preston Hizon
void connector()
{
   cout << "Processing <connector>" << endl;
   tokentype t = next_token();
   if (t == CONNECTOR) //if the token is a CONNECTOR
   {
      match(CONNECTOR); //match it
   }
   else //if the token is not a CONNECTOR, do nothing (epsilon)
   {
      cout << "Epsilon production for <connector>" << endl;
   }
}
// Grammar: 7  <noun> -> WORD1 | PRONOUN
// Done by: Preston Hizon
void noun()
{
   cout << "Processing <noun>" << endl;
   tokentype t = next_token();
   if (t == WORD1 || t == PRONOUN)
   {
      match(t);
   }
   else
   {
      syntaxerror2(saved_lexeme, "noun");
   }
}
// Grammar: 8  <verb> -> WORD2
// Done by: Preston Hizon
void verb()
{
   cout << "Processing <verb>" << endl;
   tokentype t = next_token();
   if (t == WORD2)
   {
      match(WORD2);
   }
   else
   {
      syntaxerror2(saved_lexeme, "verb");
   }
}
// Grammar: 9  <be> -> IS | WAS
// Done by: Preston Hizon
void be()
{
   cout << "Processing <be>" << endl;
   tokentype t = next_token();
   if (t == IS || t == WAS)
   {
      match(t);
   }
   else
   {
      syntaxerror2(saved_lexeme, "be");
   }
}
// Grammar: 10  <tense> -> VERBPAST | VERBPASTNEG | VERB | VERBNEG
// Done by: Preston Hizon
void tense()
{
   cout << "Processing <tense>" << endl;
   tokentype t = next_token();
   if (t == VERBPAST || t == VERBPASTNEG || t == VERB || t == VERBNEG)
   {
      match(t);
   }
   else
   {
      syntaxerror2(saved_lexeme, "tense");
   }
}

void story(){
   // **
}  // to be implemented as part of the assignment

//----------- Driver ---------------------------

// The new test driver to start the parser
// You don't need to change this part of the code.
int main()
{
  story();
  return 0;
}// end
//** require no other input files!
