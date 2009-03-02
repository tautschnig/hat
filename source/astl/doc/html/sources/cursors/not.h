#ifndef ASTL_CLASS_COMPLEMENT_CURSOR
#define ASTL_CLASS_COMPLEMENT_CURSOR

const int SRC = 0, AIM = 1;

template <class ForwardCursor, unsigned int min_letter = 0, unsigned int max_letter = 256>
class complement_cursor 
{
protected:
  static Tag sink_tag;
  ForwardCursor c;
  unsigned int l;
  bool sink[2];

public:
  typedef complement_cursor             self;
  typedef typename ForwardCursor::State State;
  typedef typename ForwardCursor::Tag   Tag
  
  complement_cursor(const ForwardCursor &x)
    : c(x), l(min_letter) { 
      sink[SRC] = sink[AIM] = false;
    }

  State src() const {
    return sink[SRC] ? State() : c.src();
  }

  State aim() const {
    return sink[AIM] ? State() : c.aim();
  }    

  const Tag& src_tag() const {
    return sink[SRC] ? sink_tag : c.src_tag();
  }
  
  const Tag& aim_tag() const {
    return sink[AIM] ? sink_tag : c.aim_tag();
  }    
  
  bool src_final() const {
    return sink[SRC] || !c.src_final();
  }
  
  bool aim_final() const {
    return sink[AIM] || !c.aim_final();
  }

  unsigned int letter() const {
    return l;
  }

  void forward() {
    if (!sink[SRC])
      if (!sink[AIM]) 
        c.forward();
      else sink[SRC] = true;
  }
  
  bool forward(unsigned int a) {
    sink[SRC] = sink[SRC] || !c.forward(a);
    return true;
  }
  
  unsigned int letter() const {
    return l;
  }
  
  bool first_transition() {
    l = min_letter;
    sink[AIM] = !sink[SRC] && !c.find(0); 
    return true;
  }
  
  bool next_transition() {
    ++l;
    if (l < max_letter && !sink[SRC])
      sink[AIM] = !c.find(l);
    return l < max_letter;
  }

  bool find(unsigned int a) {
    if (!sink[SRC])
      sink[AIM] = !c.find(a);
    l = a;
    return true;
  }

  bool operator== (const self &x) const {
    if (sink[SRC])
      return x.sink[SRC];
    if (x.sink[SRC])
      return false;
    return src() == x.src() && letter() == x.letter();
};    

#endif // ASTL_CLASS_COMPLEMENT_CURSOR
    


