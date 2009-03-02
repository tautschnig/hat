#ifndef ASTL_SET_OPERATION_CURSORS
#define ASTL_SET_OPERATION_CURSORS

// Defines:
// template union_cursor (forward cursor adapter)
// template intersection_cursor (forward cursor adapter)
// template diff_cursor (forward cursor adapter)
// template sym_diff_cursor (forward cursor adapter)
// template concatenation_cursor (forward cursor adapter)

// These adapters are binary adapters: they adapt two forward cursors

// Instanciation parameters:
// 1. ForwardCursor1: left cursor type
// 2. ForwardCursor2: right cursor type
//
// Requirements: 
// 1. Outgoing transitions must be sorted in increasing order
//
// Constructors:
// 1. Two forward cursors

// Implémentations de find à vérifier
// TODO: optimisations
// On risque d'avoir des problèmes avec src_final().

#include <list>

template <class ForwardCursor1, class ForwardCursor2>
class union_cursor
{
protected:
  ForwardCursor1 x1;
  ForwardCursor2 x2;
  bool ok1, ok2;   // ok1,2 == true <=> x1,2 is on a defined state (not the sink state)

public:
  typedef pair<typename ForwardCursor1::State, typename ForwardCursor2::State> State;

  union_cursor(const ForwardCursor1 &x1, const ForwardCursor2 &x2)
    : x1(x1), x2(x2), ok1(true), ok2(true)
  { }

  bool operator == (const union_cursor &x) const {
    return x1 == x.x1 && x2 == x.x2 && ok1 == x.ok1 && ok2 == x.ok2;
  }

  void forward() {
    if (!ok1)  // case (X, q2)
      x2.forward();
    else
      if (!ok2) // case (q1, X)
	x1.forward();
      else      // case (q1, q2), move along transition with smallest letter
	        // possibly both
	if (x1.letter() == x2.letter()) {
	  x1.forward();
	  x2.forward();
	}
	else
	  if (x1.letter() < x2.letter()) {
	    x1.forward();
	    ok2 = false;
	  }
	  else {
	    x2.forward();
	    ok1 = false;
	  }
  }

  bool first_transition() {
    ok1 = ok1 && x1.first_transition();
    ok2 = ok2 && x2.first_transition();
    return (ok1 || ok2);
  }

  bool next_transition() {
    if (ok1)
      if (ok2) {   // case (q1, q2)
	// on prend la transition avec la plus "petite" lettre et on passe à la
	// suivante (si x1.letter() == x2.letter() on passe à la suivante sur les 2)
	unsigned int tmp = x1.letter();
	if (tmp <= x2.letter())
	  ok1 = x1.next_transition();
	if (x2.letter() <= tmp)
	  ok2 = x2.next_transition();
      }
      else       // case (q1, X)
	ok1 = x1.next_transition();
    else
        // case (X, q2) (si ok1 == false, on a forcément ok2 == true)
	ok2 = x2.next_transition();
    
    return (ok1 || ok2);
  }

  unsigned int letter() const {
    // On n'a le droit d'appeler letter seulement si au moins un des deux
    // curseur est non singulier:
    if (!ok1) return x2.letter();
    else
      if (!ok2) return x1.letter();
    else
      return min(x1.letter(), x2.letter());
  }

  bool find(unsigned int letter) {
    bool f1 = ok1 && x1.find(letter), f2 = ok2 && x2.find(letter);
    if (f1 || f2) {
      ok1 = f1;
      ok2 = f2;
      return true;
    }
    return false;
  }

  bool forward(unsigned int letter) {
    ok1 = ok1 && x1.forward(letter);
    ok2 = ok2 && x2.forward(letter);
    return (ok1 || ok2);
  }

  // Under construction. Do not use:
  State src() const {
    return make_pair(x1.src(), x2.src());
  }

  // Under construction. Do not use:
  State aim() const {
    return make_pair(x1.aim(), x2.aim());
  }

  bool src_final() const {
    return ((ok1 && x1.src_final()) || (ok2 && x2.src_final()));
  }

  bool aim_final() const {
    return ((ok1 && x1.aim_final()) || (ok2 && x2.aim_final()));
  }
};

template <class ForwardCursor1, class ForwardCursor2>
class intersection_cursor
{
protected:
  ForwardCursor1 x1;
  ForwardCursor2 x2;   

public:
  typedef pair<typename ForwardCursor1::State, typename ForwardCursor2::State> State;
 
  intersection_cursor(const ForwardCursor1 &x1, const ForwardCursor2 &x2)
    : x1(x1), x2(x2)
  { }

  State src() const {
    return State(x1.src(), x2.src());
  }

  State aim() const {
    return State(x1.aim(), x2.aim());
  }

  bool operator== (const intersection_cursor &y) const {
    return x1 == y.x1 && x2 == y.x2;
  }

  void forward() {
    x1.forward();
    x2.forward();
  }

  bool first_transition() {
    if (x1.first_transition() && x2.first_transition())
      {
	bool both_transitions_exist;
	do {
	  if (*x1 < *x2) 
	    both_transitions_exist = x1.next_transition();
	  else
	    if (*x2 < *x1)
	      both_transitions_exist = x2.next_transition();
	    else    //  *x1 == *x2 
	      return true;
	} while (both_transitions_exist);
	return false;
      }
    return false;
  }

  bool next_transition() {
    if (x1.next_transition() && x2.next_transition())
      {
	bool both_transitions_exist;
	do 
	  if (*x1 < *x2) 
	    both_transitions_exist = x1.next_transition();
	  else
	    if (*x2 < *x1)
	      both_transitions_exist = x2.next_transition();
	    else    //  *x1 == *x2
	      return true;
	while (both_transitions_exist);
	return false;
      }
    return false;
  }

  unsigned int letter() const {
    return x1.letter();
  }

  bool find(unsigned int letter) {
    return (x1.find(letter) && x2.find(letter));
  }

  bool forward(unsigned int letter) {
    // On n'a toujours pas décidé ce qu'il se passait lorsqu'on demande
    // à avancer sur une transition qui n'existe pas. 2 possibilités :
    // 1. Le curseur n'avance pas
    // 2. Le curseur passe dans un état non défini (valeur singulière)
    // => quelque soit la décision, les deux curseurs doivent se retrouver
    // dans le même état => il faut appeler forward(letter) sur les deux
    // curseurs (donc pas de x1.forward(letter) && x2.forward(letter) à cause de
    // l'évaluation lazy des expressions booléennes)
    bool r1 = x1.forward(letter);  
    bool r2 = x2.forward(letter);
    return r1 && r2;
  }

  bool src_final() const {
    return (x1.src_final() && x2.src_final());
  }

  bool aim_final() const {
    return (x1.aim_final() && x2.aim_final());
  }
};
  
template <class ForwardCursor1, class ForwardCursor2>
class diff_cursor
{
protected:
  ForwardCursor1         x1;
  mutable ForwardCursor2 x2;  // mutable because methods *_final() are const 
  bool ok2;       // ok2 == true <=> x2 is currently in use

public:
  typedef typename ForwardCursor1::State State;
  
  diff_cursor(const ForwardCursor1 &x1, const ForwardCursor2 &x2)
    : x1(x1), x2(x2), ok2(true)
    { }
  
  bool operator== (const diff_cursor &y) const {
    if (ok2)  
      return y.ok2 && x2 == y.x2 && x1 == y.x1;
    else
      return !y.ok2 && x1 == y.x1;
  }

  unsigned int letter() const {
    return x1.letter();
  }

  void forward() {
    ok2 = ok2 && x2.forward(*x1);
    x1.forward();
  }

  bool first_transition() {
    return x1.first_transition();
  }

  bool next_transition() {
    return x1.next_transition();
  }

  bool find(unsigned int letter) {
    return (x1.find(letter));
  }

  bool forward(unsigned int letter) {
    ok2 = ok2 && x2.forward(letter);
    return x1.forward(letter);
  }

  State src() const {
    return x1.src();
  }

  State aim() const {
    return x1.aim();
  }

  bool src_final() const {
    if (ok2)
      return x1.src_final() && !x2.src_final();
    else
      return x1.src_final();
  }

  bool aim_final() const {
    if (ok2)
      return x1.aim_final() && x2.find(*x1) && !x2.aim_final();
    else
      return x1.aim_final();
  }
};

// Différence symmétrique(A1, A2)
// (A1 || A2) \ (A1 && A2)
template <class C1, class C2>   // C1,C2 forward cursor types
class sym_diff_cursor 
  : public diff_cursor<union_cursor<C1, C2>, intersection_cursor<C1, C2> >
{
public:
  typedef diff_cursor<union_cursor<C1, C2>, intersection_cursor<C1, C2> > super; 
  typedef pair<typename C1::State, typename C2::State> State;

  sym_diff_cursor(const C1 &x1, const C2 &x2)
    : super(union_cursor<C1, C2>(x1, x2), intersection_cursor<C1, C2>(x1, x2))
  { }
};


/*
// Version non testée donc buggée :-)
// Pour une version peut-être plus optimale que la précédente (à voir):  
template <class ForwardCursor1, class ForwardCursor2>
class sym_diff_cursor
{
protected:
  ForwardCursor1 x1;
  ForwardCursor2 x2;
  bool ok2;       // ok2 == true <=> x2 has no singular value (is a defined
                       // state and is usable)

public:
  sym_diff_cursor(const ForwardCursor1 &x1, const ForwardCursor2 &x2)
    : x1(x1), x2(x2), ok2(true)
  { }

  void forward() {
    ok2 = ok2 && x2.forward(*x1);
    x1.forward();
  }

  bool first_transition() {
    return x1.first_transition();
  }

  bool next_transition() {
    return x1.next_transition();
  }

  // Lettre courante:
  unsigned int operator* () const {
    return *x1;
  }

  bool find(unsigned int letter) {
    return (x1.find(letter));
  }

  bool forward(unsigned int letter) {
    ok2 = ok2 && x2.forward(letter);
    return x1.forward(letter);
  }

  bool src_final() const {
    if (ok2)
      return x1.src_final() && !x2.src_final();
    else
      return x1.src_final();
  }

  bool aim_final() const {
    if (ok2)
      return x1.aim_final() && !x2.aim_final();
    else
      return x1.aim_final();
  }

  bool final() const {
    if (ok2)
      return x1.final() && !x2.final();
    else
      return x1.final();    
  }
};

*/

// Concaténation du langage reconnu par ForwardCursor1 et ForwardCursor2
// Lors de la construction, ForwardCursor2 doit être positionné sur l'état
// initial du 2ème automate

// Prédicat pour la recherche de la transition d'étiquette minimum grâce à
// l'algorithme standard min_element
template <class ForwardCursor>
struct compare_cursor : public binary_function<ForwardCursor, ForwardCursor, bool>
{
  bool operator() (const ForwardCursor &x, const ForwardCursor &y) const {
    return *x < *y;
  }
};

template <class ForwardCursor1, class ForwardCursor2>
class concatenation_cursor
{
protected:
  ForwardCursor1 x1;
  ForwardCursor2 i;
  list<ForwardCursor2> x2;
  bool ok1;
  unsigned int min_letter;

public:
  concatenation_cursor(const ForwardCursor1 &c1, const ForwardCursor2 &c2)
    : x1(c1), i(c2), ok1(true) { 
    if (x1.src_final()) x2.push_back(i);
  }

  void forward() {
    for(list<ForwardCursor2>::iterator j = x2.begin(); j != x2.end(); )
      if ((*j).letter() == min_letter) (*j++).forward();
      else x2.erase(j++);
    
    if (ok1 && *x1 == min_letter) {
      x1.forward();
      if (x1.src_final()) x2.push_back(i);
    }
    else ok1 = false;
  }

  bool first_transition() {
    ok1 = ok1 && x1.first_transition();
    if (ok1) min_letter = *x1;
    else 
      if (!x2.empty()) min_letter = **x2.begin();
      else return false;
    bool result = false;
    for(list<ForwardCursor2>::iterator j = x2.begin(); j != x2.end();)
      if ((*j).first_transition()) {
	result = true;
	if ((**j) < min_letter)
	  min_letter = **j;
	++j;
      }
      else
	x2.erase(j++);
    return ok1 || result;
  }

  bool next_transition() {
    if (ok1 && *x1 == min_letter) 
      ok1 = x1.next_transition();
    unsigned int next_min = min_letter;
    if (ok1) next_min = *x1;
    else 
      if (!x2.empty()) next_min = **x2.begin();
      else return false;
    for(list<ForwardCursor2>::iterator j = x2.begin(); j != x2.end();)
      if (**j == min_letter)
	if ((*j).next_transition()) {
	  if (**j < next_min)
	    next_min = **j;
	  ++j;
	}
	else x2.erase(j++);
      else ++j;

    if (min_letter == next_min)
      return false;
    min_letter = next_min;
    return true;
  }
    
  // Lettre courante:
  unsigned int operator* () const {
    return min_letter;
  }

  /*
  bool find(unsigned int letter) {
    return ((ok1 && x1.find(letter)) || (ok2 && x2.find(letter)));
  }
  
  bool forward(unsigned int letter) {
    ok1 = ok1 && x1.forward(letter);
    if (ok1 && x1.src_final())
      {
	x2 = i;
	ok2 = true;
      }
    else
      ok2 = ok2 && x2.forward(letter);
    return (ok1 || ok2);
  }
  */
  bool src_final() const {
    for(list<ForwardCursor2>::const_iterator j = x2.begin(); j != x2.end(); ++j)
      if ((*j).src_final()) return true;
    return false;
  }

  bool aim_final() const {
    for(list<ForwardCursor2>::const_iterator j = x2.begin(); j != x2.end(); ++j)
      if ((*j).aim_final()) return true;
    return false;
  }

  bool final() const {
    return aim_final();
  }

  bool operator== (const concatenation_cursor &x) const {
    return x1 == x.x1 && x2 == x.x2;
  }
};    

#endif




