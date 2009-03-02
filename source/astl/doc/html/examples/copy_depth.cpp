#include <astl.h>
#include <dfa_matrix.h>
#include <dfa_map.h>
#include <language.h>
#include <iterator>
#include <iostream>
#include <copy.h>
#include <minimize.h>
#include <cursor.h>

//first, declaring an appropriate assignement function
struct assign
{
   minimization_tag operator() (minimization_tag &t, const default_tag &u) 	    {return (t);}
};

//code corresponding to the DFA example, without
//the 10 to 8 transition, in order to avoid cyclicity

main()
{
   //spécifie the type of the DFA
   typedef DFA_matrix<char_subset<'a','g'> > DFA_type;
   typedef DFA_map<char_subset<'a','z'>,minimization_tag> DFA2_type;
	
   //initialising the DFA, empty
   DFA_type dfa;
   DFA2_type dfa2;
   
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
   cout<<"orignal DFA"<<endl;
   language(ostream_iterator<char>(cout), dfirstc(dfa));
   cout<<"copied DFA"<<endl;
   assign A;
   depth_copy(dfa2,dfa,A);
   language(ostream_iterator<char>(cout), dfirstc(dfa2)); 
}

/*OUTPUT

[root@yugoth exemples]# ./copy_depth                                         
orignal DFA
ab
abgd
afe
bcb
bcbgd
bcdd
bce
copied DFA
ab
abgd
afe
bcb
bcbgd
bcdd
bce

END OF OUTPUT*/
