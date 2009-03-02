#include <astl.h>
#include <dfa_matrix.h>
#include <astl_tree.h>
#include <language.h>
#include <iostream>
#include <iterator>
#include <cursor.h>

main()
{
 typedef DFA_matrix<plain> DFA_type;
 typedef istream_iterator<string> input;
 DFA_type dfa;
 cout<<"enter words (return to separe, ctr-D to end)"<<endl;
 tree_build(dfa, input(cin), input());
 cout<<"words reconized by your DFA"<<endl;
 language(ostream_iterator<plain::char_type>(cout), dfirstc(dfa));
}

/*OUTPUT

[root@yugoth exemples]# ./tree
enter words (return to separe, ctr-D to end)
stl
astl
template
iterator
input iterator
container
function
function object
functor
words reconized by your DFA
astl
container
function
function object
functor
input iterator
iterator
stl
template

*/
