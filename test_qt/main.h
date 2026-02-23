#include <QObject>

class MaClass : public QObject
{

	Q_OBJECT

public:
	MaClass(int a) {}
	virtual ~MaClass() {}

public slots:
	int ma_taille(int len, char *name, float size) { return 0; }
	virtual bool is_ok() = 0;
	void no_ret(double width) {}
	void touch() {}
};

class MaClassNext : public MaClass
{
	Q_OBJECT

public:
	MaClassNext() : MaClass(5) {}

public slots:
	int mon_poids(int age, int copain_count, float sympathie) { return 12; }
	virtual bool is_ok() { return false; }
};