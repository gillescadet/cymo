//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreManualObject.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_ogre_draw.h"

using namespace CYMO;

//OgreDraw

void OgreDraw::draw_line(Ogre::ManualObject *object, 
						 const Ogre::Vector3 &p1, 
						 const Ogre::Vector3 &p2, 
						 float line_width, 
						 const Ogre::Vector3 &normalised_up_axis, 
						 QString material)
{
	Ogre::Vector3 dir = p2 - p1;
	float dir_len = dir.normalise();
	int segment_count = 1 + dir_len / (line_width * 10);
	segment_count = __min(segment_count, 100);
	const float delta = 1.0f / segment_count;	
	const float inv_width = 1.0f / line_width;
	Ogre::Vector3 right = dir.crossProduct(normalised_up_axis);
	dir *= dir_len;
	right *= line_width * 0.5f;
	object->begin(material.toStdString(), Ogre::RenderOperation::OT_TRIANGLE_STRIP);
	for (int i = 0; i <= segment_count; i++) { //top-left, bottom-left, top-right, bottom-right and so on (2 triangles by segment)
		Ogre::Vector3 p = p1 + i * delta * dir;
		//top
		object->position(p - right);
		object->normal(normalised_up_axis);
		object->textureCoord(delta * inv_width, 1);		
		//bottom
		object->position(p + right);	
		object->normal(normalised_up_axis);
		object->textureCoord(delta * inv_width, 0);		
		
	}
	object->end();
}