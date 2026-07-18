#ifndef CTEST_H
#define CTEST_H

class cTest {
public:
  cTest();
  int read() const;
  void write(int value);

private:
  int cValue;
};

#endif
