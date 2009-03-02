#ifndef ASTL_CURSOR_COPY
#define ASTL_CURSOR_COPY

#include <map>

// UNDER CONSTRUCTION !!!!!!!!!!!!!!!!!!!!!!!!
// TODO: problème de l'état initial, problème de la copie des
// tags

// Un bout de scotch pour être sûr qu'un nouvel état ajouté au mapping soit initialisé
// avec la valeur null_state, c'est-à-dire 0 (totalement non générique...)
template <class State>
struct safe_state
{
  State q;
  safe_state(State p = State(0))
    : q(p)
  { }
  operator State () const {
    return q;
  }
  safe_state& operator= (State p) {
    q = p;
    return *this;
  }
  bool operator== (State p) const {
    return q == p;
  }
};

// Algorithm:   ccopy (cursor copy)
// Description: copy depth-first range [first, last) into a DFA during ascending
//              stage of the depth-first traversal triming uneeded paths
// Input:       two depth-first cursor and a DFA
// Output:      none
  
template <class DFirstCursor, class DFA>
void ccopy(DFirstCursor &first, const DFirstCursor &last, DFA &out)
{
  typedef map<typename DFirstCursor::State, safe_state<typename DFA::State> > mapper;
  mapper mapping;
  while (first != last) {     // while not end of range
    while(first.forward());   // get down as much as possible

    // copy aim state if final:
    typename DFA::State p;
    if (first.aim_final()) {
      typename DFA::State &dest = mapping[first.aim()];
      if (dest == out.null_state) dest = out.new_state();
      out.final(dest) = true;
      p = dest;
    }
    else p = out.null_state;

    do {                      // while moving backward (pop) copy current
                              // transition (q, first.letter(), p) 
      // copy source state if needed:
      if (p != out.null_state || first.src_final()) {
	safe_state<typename DFA::State> &q = mapping[first.src()];
	if (q == out.null_state) {
	  q = out.new_state();
	  out.final(q) = first.src_final();
	}
	// copy transition:
	if (p != out.null_state)
	  out.set_trans(q, first.letter(), p);
	// shift (q, first.letter(), p) => (q', first.letter()', q)
	p = q;
      }
      else {  // retrieve source state copy
	mapper::const_iterator i = mapping.find(first.src());
	if (i != mapping.end())   // else p == out.null_state
	  p = (*i).second;      
      }      
    } while (! first.forward());
  }
}

// Algorithm:   clone
// Description: copy depth-first range [first, last) into a DFA in descending
//              stage of the depth-first traversal making thus an exact copy of
//              the "composante connexe"
// Input:       two depth-first cursor and a DFA
// Output:      none
  
template <class DFirstCursor, class DFA>
void clone(DFirstCursor &first, const DFirstCursor &last, DFA &out)
{
  map<typename DFirstCursor::State, safe_state<typename DFA::State> > mapping;
  while (first != last) {     // while not end of range

    // copy source state if needed:
    safe_state<typename DFA::State> &source = mapping[first.src()];
    if (source == out.null_state) {
      source = out.new_state();
      out.final(source) = first.src_final();
    }
    typename DFA::State q = source;

    do {                      // while moving forward
                              // copy current transition (q, first.letter(), p)
      // copy aim state if needed:
      safe_state<typename DFA::State> &p = mapping[first.aim()];
      if (p == out.null_state) {
	p = out.new_state();
	out.final(p) = first.aim_final();
      }

      // copy transition:
      out.set_trans(q, first.letter(), p);
      // shitft (q, first.letter(), p) => (p, first.letter()', p')
      q = p;
    } while (first.forward());

    while (!first.forward());   // pop
  }
}

#endif      










