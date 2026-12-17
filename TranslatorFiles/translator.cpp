#include<iostream>
#include<fstream>
#include<string>
#include <map>
using namespace std;

/* INSTRUCTION:  Complete all ** parts.
   Copy functions in parser.cpp here.
   but the old main() function in parser.cpp should be removed.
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
  cout << "LEXICAL ERROR: invalid token " << w << endl;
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

tokentype saved_token; //holds the type of the token we are currently looking at
string saved_lexeme; //holds the text of that token
bool token_ready = false; //true if there is already a token waiting to be matched 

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

void story(); 
void story_prime();
void sentence();
void after_subject();
void after_noun();
void after_object();
void connector();
void noun();
void verb();
void be();
void tense();

// Grammar: 1  <story> -> <sentence> <story_prime>
// Done by: carly truong
void story()
{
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

//=================================================
// File translator.cpp written by Group Number: 10
//=================================================

// ----- Additions to the parser.cpp ---------------------

// ** Declare Lexicon (i.e. dictionary) that will hold the content of lexicon.txt
// Make sure it is easy and fast to look up the translation.
// Do not change the format or content of lexicon.txt 
//  Done by: ** 


// ** Additions to parser.cpp here:
//    getEword() - using the current saved_lexeme, look up the English word
//                 in Lexicon. If it is there return the English word, otherwise return the original lexeme
//  Done by: Yasir Gonzalez


string getEword(const string& word){
  static const map<string, string> lexicon = {
    {"watashi", "I/me"}, {"anata", "you"}, {"kare", "he/him"}, {"kanojo", "she/her"}, {"sore", "it"}, 

    {"mata", "Also"}, {"soshite", "Then"}, {"shikashi", "However"}, {"dakara", "Therefore"}, 

    {"daigaku", "college"}, {"kurasu", "class"}, {"hon", "book"}, {"tesuto", "test"},
    {"ie", "home"}, {"isu", "chair"}, {"seito", "student"}, {"sensei", "teacher"}, {"tomodachi", "friend"}, 
    {"jidoosha", "car"}, {"gyuunyuu", "milk"}, {"biiru", "beer"}, {"choucho", "butterfly"},
    {"ryouri", "cooking"}, {"toire", "restroom"}, {"gohan", "meal"}, {"okane", "money"},

    {"yasashii", "easy"}, {"muzukashii", "difficult"}, {"ureshii", "pleased"},
    {"shiawase", "happy"}, {"kanashii", "sad"}, {"omoi", "heavy"}, {"oishii", "delicious"}, 
    {"tennen", "natural"},

    {"nakI", "cry"}, {"ikI", "go"}, {"tabE", "eat"}, {"ukE", "take"},
    {"kakI", "write"}, {"yomI", "read"}, {"nomI", "drink"}, {"agE", "give"},
    {"moraI", "recieve"}, {"butsI", "hit"}, {"kerI", "kick"},
    {"shaberI", "talk"}, {"yarI", "do"}, {"yorokobI", "enjoy"}
  };

  auto it = lexicon.find(word);
  return (it != lexicon.end()) ? it->second :word;

}

// ----- Changes to the parser.cpp content ---------------------

// ** Comment update: Be sure to put the corresponding grammar 
//    rule with translator rules above each non-terminal function.

// ** Remove the print() statements in each non-terminal function and match().

// ** Each non-terminal function should return the translated English string.


string story(); 
string story_prime();
string sentence();
string after_subject();
string after_noun();
string after_object();
string connector();
string noun();
string verb();
string be();
string tense();

// Grammar: <story> -> <sentence> <story_prime>
// Translation: T(<story>) = T(<sentence>) + '\n' + T(<story_prime>)
// Done by: Carly Truong
string story() {
    string s1 = sentence();
    string s2 = story_prime();
    return s1 + "\n" + s2;
}

// Grammar: <story_prime> -> <sentence> <story_prime> | epsilon
// Translation: T(<story_prime>) = T(<sentence>) + '\n' + T(<story_prime>)
//              T(<story_prime>) = ""
//Done by: Carly Truong
string story_prime() {
    if (next_token() == CONNECTOR || next_token() == WORD1 || next_token() == PRONOUN) {
        string s1 = sentence();
        string s2 = story_prime();
        return s1 + "\n" + s2;
    }
    return "";
}

// Grammar: <sentence> -> <connector> <noun> SUBJECT <after_subject>
// Translation: T(<sentence>) = T(<connector>) + T(<noun>) + T(<after_subject>)
// Done by: Carly Truong
string sentence() {
    string s1 = connector();
    string s2 = noun();
    match(SUBJECT);
    string s3 = after_subject();
    return s1 + s2 + s3;
}

string after_subject() {
    if (next_token() == WORD2) {
        string s1 = verb();
        string s2 = tense();
        match(PERIOD);
        return s1 + s2;
    }
    else if (next_token() == WORD1 || next_token() == PRONOUN) {
        string s1 = noun();
        string s2 = after_noun();
        return s2 + s1;
    }
    else {
        syntaxerror2(saved_lexeme, "after_subject");
    }
    return "";
}

// Grammar: <after_noun> -> <be> PERIOD | DESTINATION <verb> <tense> PERIOD | OBJECT <after_object>
// Translation: T(<after_noun>) = T(<be>)
//              T(<after_noun>) = T(<verb>) + T(<tense>) + "to "
//              T(<after_noun>) = T(<after_object>)
//Done by: Carly Truong
string after_noun() {
    if (next_token() == IS || next_token() == WAS) {
        string s1 = be();
        match(PERIOD);
        return s1;
    }
    else if (next_token() == DESTINATION) {
        match(DESTINATION);
        string s1 = verb();
        string s2 = tense();
        match(PERIOD);
        return s1 + s2 + "to ";
    }
    else if (next_token() == OBJECT) {
        match(OBJECT);
        string s1 = after_object();
        return s1;
    }
    else {
        syntaxerror2(saved_lexeme, "after_noun");
    }
    return "";
}

// Grammar: <after_object> -> <verb> <tense> PERIOD | <noun> DESTINATION <verb> <tense> PERIOD
// Translation: T(<after_object>) = T(<verb>) + T(<tense>)
//              T(<after_object>) = T(<verb>) + T(<tense>) + "to " + T(<noun>)
// Done by: Yasir Gonzalez
string after_object() 
{
  if (next_token() == WORD2){
    string s1 = verb();
    string s2 = tense();
    match(PERIOD);
    return s1 + s2;
  } else if (next_token() == WORD1 || next_token() == PRONOUN) {
    string s1 = noun();
    match(DESTINATION);
    string s2 = verb();
    string s3 = tense();
    match(PERIOD);
    return s2 + s3 + "to" + s1;
  } else {
    syntaxerror2(saved_lexeme, "after_object");
  }
  return "";
}

// Grammar: <connector> -> CONNECTOR | epsilon
// Translation: T(<connector>) = getEword(saved_lexeme) + ' '
//              T(<connector>) = ""
// Done by: Yasir Gonzalez
string connector() 
{
  if(next_token() == CONNECTOR) {
    match(CONNECTOR);
    return getEword(saved_lexeme) + "";
  }
  return "";
}

// Grammar: <noun> -> WORD1 | PRONOUN
// Translation: T(<noun>) = getEword(saved_lexeme) + ' '
// Done by: Yasir Gonzalez
string noun() 
{
  if(next_token() == WORD1){
    match(WORD1);
  } else if(next_token() == PRONOUN){
    match(PRONOUN);
  } else {
    syntaxerror2(saved_lexeme, "noun"); 
    return "";
  }
  return getEword(saved_lexeme + " ");
}

// Grammar: <verb> -> WORD2
// Translation: T(<verb>) = getEword(saved_lexeme) + ' '
// Done by: 
string verb() 
{
  match(WORD2);
  return getEword(saved_lexeme) + " ";
}

// Grammar: <be> -> IS | WAS
// Translation: T(<be>) = "IS "
//              T(<be>) = "WAS "
// Done by: Yasir Gonzalez
string be() 
{
  if (next_token() == IS) {
    match(IS);
    return "IS ";
  } else if(next_token() == WAS) {
    match(WAS);
    return "WAS ";
  } else {
    syntaxerror2(saved_lexeme, "be");
  }
  return "";

}

// Grammar: <tense> -> VERBPAST | VERBPASTNEG | VERB | VERBNEG
// Translation: T(<tense>) = "VERBPAST "
//              T(<tense>) = "VERBPASTNEG "
//              T(<tense>) = "VERB "
//              T(<tense>) = "VERBNEG "
// Done by: 
string tense() 
{
  if (next_token() == VERBPAST){
    match(VERBPAST);
    return "VERBPAST ";
  } else if(next_token() == VERBPASTNEG) {
    match(VERBPASTNEG);
    return "VERBPASTNEG";
  } else if(next_token() == VERB) {
    match(VERB);
    return "VERB";
  } else if(next_token()== VERBNEG){
    match(VERBNEG);
    return "VERBNEG";
  } else {
    syntaxerror2(saved_lexeme, "tense");
  }
  return "";
}
//----------- Driver ---------------------------

// The new test driver to start the translator
// You don't need to change this part of the code.
int main()
{
  string s = story();
  cout << s;
  return 0;
}// end
//** require no other input files!


