#include <astl.h>
#include <dfa_matrix.h>
#include <astl_tree.h>
#include <language.h>
#include <minimize.h>
#include <cursor.h>
#include <string>
#include <iterator>
#include <iostream>

main()
{
 typedef DFA_matrix<plain, minimization_tag> DFA_type;
 typedef istream_iterator<string> Entry;
 DFA_type dfa;
 cout<<"enter words (return to separe, ctr-D to end)"<<endl;
 tree_build(dfa,Entry(cin),Entry());
 cout<<"words reconized by your DFA"<<endl;
 language(ostream_iterator<char>(cout), dfirstc(dfa));
 cout<<"states count:"<<dfa.state_count()<<endl;
 cout<<"now minimizing"<<endl;
 acyclic_minimization(dfa);
 cout<<"states count:"<<dfa.state_count()<<endl;
 cout<<"language...again..."<<endl;
 language(ostream_iterator<char>(cout), dfirstc(dfa));
}

/*OUTPUT

[root@yugoth exemples]# ./minimize 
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
states count:63
now minimizing
states count:46
language...again...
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
