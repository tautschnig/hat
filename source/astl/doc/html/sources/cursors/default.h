#ifndef ASTL_CLASS_DEFAULT_CURSORS
#define ASTL_CLASS_DEFAULT_CURSORS

// Defines:
// 1. template default_transition_cursor (forward cursor adapter)
// 2. template default_state_cursor      (forward cursor adapter)

// NON TESTE !!!!!!!!!!!!

// A default_transition_cursor uses the transition labelled with default_letter
// when required transition is undefined.
//
// Instanciation parameters:
// 1. ForwardCursor: the cursor type to be adapted. 
//
// Requirements:
// None
//

template <class ForwardCursor>
class default_transition_cursor : public ForwardCursor
{
protected:
  unsigned int def_letter;

public:
  typedef ForwardCursor             super;
  typedef default_transition_cursor self;
  
  default_transition_cursor(const ForwardCursor &x, unsigned int default_letter)
    : super(x), def_letter(default_letter)
    { }

  bool forward(unsigned int letter) {
    return super::forward(letter) || super::forward(default_letter);
  }
    
  // The default transitions does not appear in the outgoing transition traversal:
  bool first_transition() {
    if (c.first_transition()) {
      while (c.letter() == default_letter)
	if (!c.next_transition()) return false;
      return true;
    }
    return false;
  }
    
  bool next_transition() {
    do
      if (!c.next_transition()) return false;
    while (c.letter() == default_letter);
    return true;
  }

  bool find(unsigned int letter) {
    return find(letter) || find(def_letter);
  }
};

// A default_state_cursor moves to default state when required transition is undefined
// (makes the DFA complete).
//
// Instanciation parameters:
// 1. ForwardCursor: the cursor type to be adapted. 
//
// Requirements:
// 1. ForwardCursor& operator= (ForwardCursor::State q);
//
// Warning:
// This could make the automaton cyclic !!!!!!!!!!!!!!

template <class ForwardCursor>
class default_state_cursor : public ForwardCursor
{
protected:
  State def_state;

public:
  typedef ForwardCursor        super;
  typedef default_state_cursor self;
  
  default_state_cursor(const ForwardCursor &x, const State &default_state)
    : super(x), def_state(default_state)
    { }

  bool forward(unsigned int letter) {
    if (! super::forward(letter))
      *this = def_state;
    return true;
  }
};


#endif // ASTL_20_CLASS_DEFAULT_CURSORS

