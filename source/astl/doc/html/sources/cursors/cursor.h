#ifndef ASTL_CURSORS
#define ASTL_CURSORS

#include <stack>
#include <list>

template <class DFA>
class forward_cursor 
{
public:
  typedef forward_cursor      self;
  typedef typename DFA::State State;
  typedef typename DFA::Tag   Tag;

protected:
  typedef typename DFA::Edges::const_iterator edges_iterator;
  const DFA *dfa;
  State q;
  edges_iterator transition;

public:
  forward_cursor(const DFA &a, State p, unsigned int Letter) 
    : dfa(&a), q(p), transition(dfa->delta2(p).find(Letter)) 
  { }
  
  forward_cursor(const DFA &a, State p, edges_iterator t)
    : dfa(&a), q(p), transition(t)
  { }
  
  forward_cursor(const DFA &a, State p)
    : dfa(&a), q(p)
  { }

  forward_cursor(const DFA &a)
    : dfa(&a), q(a.initial())
  { }

  self& operator= (State p) {
    q = p;
    return *this;
  }

  bool operator== (const self &x) const {
    return (q == x.q && transition == x.transition);
  }

  bool first_transition() {
    return (transition = dfa->delta2(q).begin()) != dfa->delta2(q).end();
  }
  
  bool next_transition() {
    return ++transition != dfa->delta2(q).end();
  }

  void forward() {
    q = (*transition).second;
    transition = dfa->delta2(q).end();
  }

  bool find(unsigned int letter)  {
    if (dfa->delta1(q, letter) != dfa->null_state) {
      transition = dfa->delta2(q).find(letter);
      return true;
    }
    return false;
  }

  bool forward(unsigned int letter) {
    if (find(letter)) {
	forward();
	return true;
      }
    return false;
  }

  State src() const {
    return q;
  }

  State aim() const {
    return (*transition).second;
  }

  bool src_final() const {
    return dfa->final(q);
  }

  bool aim_final() const {
    return dfa->final((*transition).second);
  }

  const Tag& src_tag() const  {
    return dfa->tag(q);
  }

  const Tag& aim_tag() const {
    return dfa->tag((*transition).second);
  }

  // Not a standard requirement:
  friend ostream& operator << (ostream &out, const self &x) {
    if (x.transition != x.dfa->delta2(x.q).end())
      out << x.q << " '" << (*(x.transition)).first << "' " << (*(x.transition)).second;
    else
      out << x.q << " 'null' 0";
    return out;
  }

  // Not a standard requirement:
  bool operator < (const self &x) const {   
    // STL containers need operator < on
    // their value_type (to define < on themselves). Not a standard requirement:
    return q < x.q || (q == x.q && transition < x.transition);
  }
};

template <class ForwardCursor>
class stack_cursor : protected stack<ForwardCursor, list<ForwardCursor> >
{
public:
  typedef stack_cursor self;
  typedef stack<ForwardCursor, list<ForwardCursor> > super;
  typedef typename ForwardCursor::Tag Tag;
  typedef typename ForwardCursor::State State;

  stack_cursor(const ForwardCursor &x)
    : super() {
    super::push(x);
  }
  
  stack_cursor()  // Empty stack
    : super()
  { }

  State src() const {
    return top().src();
  }

  State aim() const {
    return top().aim();
  }

  unsigned int letter() const {
    return top().letter();
  }

  bool find(unsigned int a) {
    return top().find(a);
  } 

  bool first_transition() {
    return top().first_transition();
  }

  bool next_transition() {
    return top().next_transition();
  }

  // push:
  void forward() {
    super::push(top());
    top().forward();
  }

  // push:
  bool forward(unsigned int a) {
    if (top().find(a)) {
      super::push(top());
      top().forward();
      return true;
    }
    return false;
  }
 
  // pop:
  // return false if RESULTING stack is empty
  bool backward() {
    super::pop();
    return !empty();
  }

  bool aim_final() const {
    return top().aim_final();
  }

  bool src_final() const {
    return top().src_final();
  }

  // Compare entire stacks
  bool operator == (const self &x) const {
    return (super) *this == (super) x;
  }

  const Tag& src_tag() const {
    return top().src_tag();
  }

  const Tag& aim_tag() const {
    return top().aim_tag();
  }
};
  
// Depth first cursor
template <class StackCursor>
class dfirst_cursor
{
protected:
  StackCursor c;
  bool has_poped;

public:
  typedef dfirst_cursor               self;
  typedef typename StackCursor::Tag   Tag;
  typedef typename StackCursor::State State;

  dfirst_cursor(const StackCursor &x)
    : c(x), has_poped(false)
  {  }

  dfirst_cursor()
    : c(), has_poped(false)
  { }

  // Move forward on current transition
  // Position on first_transition() of aim
  // Return true if push, false otherwise
  bool forward() {
    if (has_poped) {
      // move on to the next outgoing transition if any otherwise pop
      if (!c.next_transition()) {
	// at edges end
	return !c.backward();
      }
      else {
	has_poped = false;
	return true;
      }
    }
    c.forward();
    if (!c.first_transition()) {
      // cannot forward so backward => pop
      c.backward();
      has_poped = true;
      return false;
    }
    return true;
  }

  bool aim_final() const {
    return c.aim_final();
  }

  bool src_final() const {
    return c.src_final();
  }
  
  State src() const {
    return c.src();
  }
  
  State aim() const {
    return c.aim();
  }

  // Semantic: a dfirst_cursor represents an algorithm stage
  // hence the operator== behavior : it compares entire stacks (see stack cursor)
  bool operator == (const self &x) const {
    return c == x.c;
  }

  const Tag& src_tag() const {
    return c.src_tag();
  }

  const Tag& aim_tag() const {
    return c.aim_tag();
  }
};

template <class T, class U>
ostream& operator << (ostream &out, stack<T, U> &x) {
  stack<T, U> tmp;
  for(; !x.empty(); )
    {
      tmp.push(x.top());
      out << endl << x.top();
      x.pop();
    }
  for(; !tmp.empty(); )
    {
      x.push(tmp.top());
      tmp.pop();
    }
  return out;
}

#ifdef ZORGLUB

// A few helper functions:

// Try to move along all the word [first, last)
// Return last valid position
template <class ForwardCursor, class InputIterator>
InputIterator forward(ForwardCursor &c, InputIterator first, InputIterator last) {
  for(; first != last && c.forward(*first); ++first);
  return first;
}

// Global function template stackc builds a default stack cursor from a forward cursor:
template <class ForwardCursor>
stack_cursor<ForwardCursor> stackc(const ForwardCursor &x) {
  return stack_cursor<ForwardCursor>(x);
}

// Global function template dfirstc builds a default depth-first cursor from a forward cursor:
template <class ForwardCursor>
dfirst_cursor<stack_cursor<ForwardCursor> > dfirstc(const ForwardCursor &x) {
  return dfirst_cursor<stack_cursor<ForwardCursor> >(stackc(x));
}

// Backward compatibility cursor
// DO NOT USE !!!
template <class DFA>
class D_cursor
{
private:
  typedef typename DFA::State State;
  DFA &dfa;
  State current_state;

public:
  D_cursor(const DFA &a) 
    : dfa((DFA &) a), current_state(a.null_state)
  { }

  void reset() {
    current_state = dfa.initial();
  }

  bool final() const {
    return dfa.final(current_state);
  }

  friend bool operator == (const D_cursor &x, const D_cursor &y) {
    return (x.current_state == y.current_state && &(x.dfa) == &(y.dfa));
  }

  bool operator == (const State &s) const {
    return (current_state == s);
  }

  // cast operator to State
  operator State() const {
    return (current_state);
  }

  // Set the cursor on a specific state
  D_cursor& operator = (State s)
  {
    current_state = s;
    return (*this);
  }

  // Return the current state the cursor is on
  const State& operator * () const {
    return (current_state);
  }

  // Move one transition forward
  // Return true if transition with 'a' exists (if cursor has moved)
  bool forward(const typename DFA::Alphabet &a)  
  {
    State aim = dfa.delta1(current_state, a);
    if (!(aim == dfa.null_state))
    {
      current_state = aim;
      return (true);
    }
    else
      return (false);
  }

  // Move n transitions forward
  // Return true if all transitions exist 
  // (if cursor has moved over ALL the transitions)
  template <class InputIterator>
  bool forward(InputIterator first, InputIterator last)
  {
    State s;
    if (first != last)
    {
      for(s = dfa.delta1(current_state, *first++); 
          first != last && s != dfa.null_state;
          s = dfa.delta1(s, *first++));

      if (s != dfa.null_state) 
      {
        current_state = s;
        return (true);
      }
      else
        return (false);
    }
    return (true);    // ?
  }

  // Return the tag associated to the current state
  typename DFA::Tag& tag() {
    return (dfa.tag(current_state));
  }

  const typename DFA::Tag& tag() const {
    return (dfa.tag(current_state));
  }
};

#endif  // ZORGLUB
      
#endif  // ASTL_CURSORS










