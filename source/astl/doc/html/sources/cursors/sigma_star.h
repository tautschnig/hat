#ifndef ASTL_CLASS_SIGMA_STAR_CURSOR
#define ASTL_CLASS_SIGMA_STAR_CURSOR

template <unsigned int min_letter = 0, unsigned int max_letter = 256>
class sigma_star_cursor
{
protected:
  static int tag;
  unsigned int l;

public:
  typedef sigma_star_cursor self;
  typedef unsigned int      State;
  typedef int               Tag;

  sigma_star_cursor()
    : l(min_letter) 
    { }

  State src() const {
    return 1;
  }

  State aim() const {
    return 1;
  }    

  const Tag& src_tag() const {
    return tag;
  }
  
  const Tag& aim_tag() const {
    return tag;
  }    
  
  bool src_final() const {
    return true;
  }
  
  bool aim_final() const {
    return true;
  }

  void forward() 
    { }
  
  bool forward(unsigned int a) {
    return true;
  }
  
  unsigned int letter() const {
    return l;
  }
  
  bool first_transition() {
    l = min_letter;
    return true;
  }
  
  bool next_transition() {
    return ++l < max_letter;
  }

  bool find(unsigned int a) {
    l = a;
    return true;
  }
};    

int sigma_star::tag = 0;

#endif // ASTL_CLASS_SIGMA_STAR_CURSOR
    


