#include <iterator>
#include <algorithm>
#include <vector>

template <class InputIterator, class OutputIterator>
void output(InputIterator first, InputIterator last, OutputIterator out)
{
  copy(first, last, out);
  cout << endl;
}

template <class DepthFirstCursor, class OutputIterator>
void language(DepthFirstCursor &first, const DepthFirstCursor &last, OutputIterator out)
{
  vector<char> word;
  for(word.reserve(32); first != last; ) {
    word.push_back(first.letter());
    if (first.aim_final()) output(word.begin(), word.end(), out);
    while (first.backward())  word.pop_back();
  }
}

