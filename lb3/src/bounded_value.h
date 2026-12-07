#ifndef BOUNDED_VALUE_H_
#define BOUNDED_VALUE_H_

class BoundedValue {
public:
	BoundedValue(int current, int maximum);

	int current() const;
	int maximum() const;
	bool IsEmpty() const;
	bool IsFull() const;

	void Increase(int amount);
	void Decrease(int amount);
	void Clear();
	void SetMaximum(int new_maximum);

private:
	void SetCurrent(int value);

	int current_;
	int maximum_;
};

#endif
