Morse Code Lookup BST
=====================
 
WHAT THE PROGRAM DOES
---------------------
1. Reads MorseTable.txt (39 characters: A-Z, 0-9, and . , ?) and inserts each
   character/Morse code pair into a Binary Search Tree.
2. Prints the whole tree with an inorder traversal (ascending ASCII order).
3. Reads Convert.txt one character at a time, converts letters to uppercase,
   looks each one up in the BST, and prints the Morse code.
   - One space between letters, three spaces between words.
   - Newlines are preserved. No leading or trailing spaces on a line.
   - Unsupported characters are skipped.
4. Frees every node in the tree before exiting.
 
FILES
-----
main.c          Runs the program (load table, print tree, translate, free tree)
bst.h / bst.c   BSTNode struct, createNode, insertNode, searchMorse,
                printInOrder, freeTree
morse.h / morse.c  loadMorseTable and translateFile
MorseTable.txt  The 39 Morse code mappings, ordered so the tree is balanced
Convert.txt     Test input (tests 1-6)
empty.txt       Empty file (test 7)
 
COMPILATION
-----------
gcc main.c bst.c morse.c -o morse
 
EXECUTION
---------
./morse                 Translates Convert.txt (default)
./morse empty.txt       Translates a different file (used for testing)
 
BALANCED TREE
-------------
MorseTable.txt is ordered by taking the middle character of the sorted list
as the root (G), then the middle of each half, and so on. Inserting in that
order produces a tree of height 6, the smallest possible height for 39 nodes.
 
TEST RESULTS
------------
Test 1 - SOS (correct translation)
  Input:  SOS
  Output: ... --- ...
  PASS
 
Test 2 - Hello (lowercase converted)
  Input:  Hello
  Output: .... . .-.. .-.. ---
  PASS
 
Test 3 - CSE 1320 (letters, numbers, spaces)
  Input:  CSE 1320
  Output: -.-. ... .   .---- ...-- ..--- -----
  PASS
 
Test 4 - HELLO, WORLD. (punctuation)
  Input:  HELLO, WORLD.
  Output: .... . .-.. .-.. --- --..--   .-- --- .-. .-.. -.. .-.-.-
  PASS
 
Test 5 - WHAT? (question mark)
  Input:  WHAT?
  Output: .-- .... .- - ..--..
  PASS
 
Test 6 - Multiple lines (newlines preserved)
  Convert.txt has 7 lines and the output has 7 matching lines (see below).
  PASS
 
Test 7 - Empty input file
  Command: ./morse empty.txt
  Output:  The tree prints, then "Translation of empty.txt:" with nothing after it.
           No crash.
  PASS
 
Test 8 - Missing input file
  Command: ./morse missing.txt
  Output:  Error: could not open missing.txt
  PASS
 
Extra - Assignment example
  Input:  SOS HELP.
  Output: ... --- ...   .... . .-.. .--. .-.-.-
  PASS (matches the expected output exactly)
 
Inorder traversal: all 39 characters print in correct ASCII order
(, . 0-9 ? A-Z). PASS
 
Memory: checked with valgrind - "All heap blocks were freed -- no leaks are possible".
 
COPIED TERMINAL OUTPUT
----------------------
$ gcc main.c bst.c morse.c -o morse
$ ./morse
Morse Code BST (inorder traversal):
, : --..--
. : .-.-.-
0 : -----
1 : .----
2 : ..---
3 : ...--
4 : ....-
5 : .....
6 : -....
7 : --...
8 : ---..
9 : ----.
? : ..--..
A : .-
B : -...
C : -.-.
D : -..
E : .
F : ..-.
G : --.
H : ....
I : ..
J : .---
K : -.-
L : .-..
M : --
N : -.
O : ---
P : .--.
Q : --.-
R : .-.
S : ...
T : -
U : ..-
V : ...-
W : .--
X : -..-
Y : -.--
Z : --..
 
Translation of Convert.txt:
... --- ...
.... . .-.. .-.. ---
-.-. ... .   .---- ...-- ..--- -----
.... . .-.. .-.. --- --..--   .-- --- .-. .-.. -.. .-.-.-
.-- .... .- - ..--..
- .... .. ...   .. ...   .-   - . ... -   --- ..-.   - .... .   -.-. ... .   .---- ...-- ..--- -----
-- --- .-. ... .   -.-. --- -.. .   -.-. --- -. ...- . .-. ... .. --- -.   - --- --- .-.. .-.-.-
$ ./morse empty.txt
  (inorder tree printout, same as above)
 
Translation of empty.txt:
$ ./morse missing.txt
  (inorder tree printout, same as above)
 
Translation of missing.txt:
Error: could not open missing.txt
