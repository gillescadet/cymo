//Gilles Cadet (November 2009)

#ifndef CYMO_MOVABLE_H
#define CYMO_MOVABLE_H

namespace CYMO
{

#if 0

	//Movable
	class Movable
	{
	public:
		Movable(QString &name, bool master);
		virtual ~Movable();

	public:		
		void clear_updates();
		unsigned char get_animation() const;
		const QQuaternion &get_orientation(quaternion) const;
		const QVector3 &get_position(position) const;		
		int get_updates() const;
		void update_animation(unsigned char animation);
		void update_orientation(const QQuaternion &orientation);
		void update_positon(const QVector3 &position);		

	private:
		enum MovableUpdate
		{
			MU_POSITION		= 1<<0,
			MU_ORIENTATION	= 1<<1,
			MU_ANIMATION	= 1<<2
		};

	private:
		const QString _name;
		bool _master;
		QVector3 _position;
		unsigned char _animation;
		QQuaternion _orientation;
		int _updates;
	};

#endif 

}

#endif //CYMO_MOVABLE_H