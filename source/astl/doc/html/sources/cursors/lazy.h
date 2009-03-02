#ifndef ASTL_CLASS_LAZY_CURSOR
#define ASTL_CLASS_LAZY_CURSOR

// Defines:
// template adapter lazy cursor

// A lazy cursor builds a DFA on-the-fly

// Instanciation parameters:
// 1. DFA: automaton class
// 2. ForwardCursor: the type of the cursor to be adapted
//
// Constructors:
// 1. A cursor and a DFA


template <class DFA, class ForwardCursor>
class lazy_cursor
{
public:
  typedef lazy_cursor         self;
  typedef typename DFA::State State;
  typedef typename DFA::Tag   Tag;

protected:
  DFA *dfa;
  forward_cursor<DFA> to;
  ForwardCursor       from;
  map<typename ForwardCursor::State, State> *mapping;

private:
  // copy transition pointed to by cursor 'from' into DFA 
  // precondition: from.src() is already copied
  void copy_transition() {
    State q;
    if (mapping->find(from.aim()) != mapping->end())
      q = (*mapping)[from.aim()];
    else {
      q = dfa->new_state();
      (*mapping)[from.aim()] = q;
    }

    dfa->set_trans(to.src(), a, q);
    dfa->final(q) = from.aim_final();
    dfa->tag(q) = from.aim_tag();
  }

public:
  lazy_cursor(const ForwardCursor &x, DFA &a)
    : dfa(&a), to(a), from(x), mapping(new map<typename ForwardCursor::State, State>) { 
    if (a.initial() == a.null_state)
      a.initial(a.new_state());
    to = forward_cursor(a, a.initial());
    (*mapping)[from.src()] = to.src();
    dfa->final(to.src()) = from.src_final();
    dfa->tag(to.src()) = from.src_tag();
  }

  self& operator= (const ForwardCursor &x) {
    c = x;
  }

  void forward() {
    from.forward();
    to.forward();
  }

  bool forward(unsigned int a) {
    if (from.find(a))
      if (to.forward(a))
	return true;
      else {  // not visited yet
	copy_transition();
	to.forward(a);
	from.forward();
	return true;
      }
    return false;
  }

  bool first_transition() {
    if (from.first_transition()) {
      if (!to.find(from.letter()))
	copy_transition();
      to.find(from.letter());
      return true;
    }
    return false;
  }

  bool next_transition() {
    if (from.next_transition()) {
      if (!to.find(from.letter()))
	copy_transition();
      to.find(from.letter());
      return true;
    }
    return false;
  }

  unsigned int letter() const {
    return to.letter();
  }
  
  State src() const {
    return to.src();
  }

  State aim() const {
    return to.aim();
  }

  const Tag& src_tag() const {
    return to.src_tag();
  }

  const Tag& aim_tag() const {
    return to.aim_tag();
  }

  bool src_final() const {
    return to.src_final();
  }

  bool aim_final() const {
    return to.aim_final();
  }
};

#endif // ASTL_CLASS_LAZY_CURSOR
