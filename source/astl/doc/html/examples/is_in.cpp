#include <astl.h>
#include <dfa_matrix.h>
#include <language.h>
#include <iterator>
#include <iostream>
#include <cursor.h>

//code corresponding to the DFA example, without
//the 10 to 8 transition, in order to avoid cyclicity

main()
{
   //specify the type of the DFA
   typedef DFA_matrix<char_subset<'a','g'> > DFA_type;
   
   //initialising the DFA, empty
   DFA_type dfa;
   
   //creating and adding the states
   DFA_type::State s[11];
   for(int i=1;i<=10;i++)
      s[i]=dfa.new_state();
      
   //setting the transitions
   dfa.set_trans(s[1],'a',s[2]);
   dfa.set_trans(s[1],'b',s[3]);   
   dfa.set_trans(s[2],'f',s[4]);
   dfa.set_trans(s[2],'b',s[5]);
   dfa.set_trans(s[3],'c',s[6]);
   dfa.set_trans(s[4],'g',s[7]);
   dfa.set_trans(s[4],'e',s[9]);
   dfa.set_trans(s[5],'g',s[8]);
   dfa.set_trans(s[6],'b',s[5]);
   dfa.set_trans(s[6],'d',s[8]);
   dfa.set_trans(s[6],'e',s[10]);
   dfa.set_trans(s[8],'d',s[10]);
   //dfa.set_trans(s[10],'a',s[8]);
   
   //declaring initial and finals states...VERY IMPORTANT...
   dfa.initial(s[1]);
   dfa.final(s[5])=true;
   dfa.final(s[9])=true;
   dfa.final(s[10])=true;
   
   //writing the language on the standart output
   language(ostream_iterator<DFA_type::Alphabet>(cout), dfirstc(dfa));
   char toto[4]={'a','b','g','d'};
   cout<<"is_in abgd ? "<<is_in(toto, toto+4, plainc(dfa))<<endl;
   cout<<"is_in abg ? "<<is_in(toto, toto+3, plainc(dfa))<<endl;
}

/*OUTPUT

[root@yugoth exemples]# ./is_in 
ab
abgd
afe
bcb
bcbgd
bcdd
bce
is_in abgd ? 1
is_in abg ? 0

END OF OUTPUT*/
