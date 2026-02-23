//Gilles Cadet (August 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreMesh.h"
#include "OgreSubMesh.h"
#include "OgreNode.h"
#include "OgreQuaternion.h"
#include "OgreVector2.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_ogre_entity_data.h"

using namespace CYMO;

//Gilles Cadet (August 2009): original code from http://www.ogre3d.org/wiki/index.php/RetrieveVertexData
OgreEntityData::OgreEntityData(Ogre::Entity *aentity, const QVector<Ogre::VertexElementSemantic> *sem_filters) :
entity(aentity),
_ref_count(0)
{
	const Ogre::MeshPtr mesh = entity->getMesh();
	//const Ogre::Vector3 &position = entity->getParentNode()->_getDerivedPosition();
	//const Ogre::Quaternion &orient = entity->getParentNode()->_getDerivedOrientation();
	//const Ogre::Vector3 &scale = entity->getParentNode()->getScale();
	if (sem_filters) _sem_filters = *sem_filters;
	else _sem_filters.append(Ogre::VES_POSITION);	
	//init coutner
	size_t current_offset = 0;
	size_t shared_offset = 0;
	size_t next_offset = 0;
	size_t index_offset = 0;
	vertex_count = index_count = 0;
	//calculate how many vertices and indices we're going to need
	bool added_shared = false;
	for (unsigned short i = 0; i < mesh->getNumSubMeshes(); ++i) { 
		Ogre::SubMesh* submesh = mesh->getSubMesh( i );		
		if (submesh->useSharedVertices) { //we only need to add the shared vertices once
			if( !added_shared ) {
				vertex_count += mesh->sharedVertexData->vertexCount;
				added_shared = true;
			}
		}
		else 
			vertex_count += submesh->vertexData->vertexCount;
		//add the indices
		index_count += submesh->indexData->indexCount;
	}
	//allocate data
	vertices = NULL;
	indices = NULL;
	tex_coords = NULL;
	for (int i = 0; i < _sem_filters.size(); i++) {
		if (_sem_filters[i] == Ogre::VES_POSITION) {
			if (vertices)
				continue;
			// Allocate space for the vertices and indices
			vertices = new Ogre::Vector3[vertex_count];
			indices = new unsigned long[index_count];
		}
		else if (_sem_filters[i] == Ogre::VES_TEXTURE_COORDINATES) {
			if (tex_coords)
				continue;
			// Allocate space for the texture coordinates
			tex_coords = new Ogre::Vector2[vertex_count];
		}
	}	
	//run through the submeshes again, adding the data into the arrays
	added_shared = false;
	for ( unsigned short i = 0; i < mesh->getNumSubMeshes(); ++i) {
		Ogre::SubMesh* submesh = mesh->getSubMesh(i);
		Ogre::VertexData* vertex_data = submesh->useSharedVertices ? mesh->sharedVertexData : submesh->vertexData;
		if((!submesh->useSharedVertices)||(submesh->useSharedVertices && !added_shared)) {
			if(submesh->useSharedVertices) {
				added_shared = true;
				shared_offset = current_offset;
			}			
			for (int sf_index = 0; sf_index < _sem_filters.size(); sf_index++) {
				Ogre::VertexElementSemantic ves = _sem_filters[sf_index];
				const Ogre::VertexElement* semElem = vertex_data->vertexDeclaration->findElementBySemantic(ves);
				if (!semElem) 
					continue;
				Ogre::HardwareVertexBufferSharedPtr vbuf = vertex_data->vertexBufferBinding->getBuffer(semElem->getSource());
				unsigned char* vertex = static_cast<unsigned char*>(vbuf->lock(Ogre::HardwareBuffer::HBL_READ_ONLY));
				float* pReal;						
				switch (ves) 
				{
				case Ogre::VES_POSITION: //vertices
					for (size_t j = 0; j < vertex_data->vertexCount; ++j, vertex += vbuf->getVertexSize()) {
						semElem->baseVertexPointerToElement(vertex, &pReal);
						Ogre::Vector3 pt(pReal[0], pReal[1], pReal[2]);
						//vertices[current_offset + j] = (orient * (pt * scale)) + position;
						vertices[current_offset + j] = pt;
					}
					break;
				case Ogre::VES_TEXTURE_COORDINATES: //texture coordinates				
					for (size_t j = 0; j < vertex_data->vertexCount; ++j, vertex += vbuf->getVertexSize()) {
						semElem->baseVertexPointerToElement(vertex, &pReal);
						tex_coords[current_offset + j] = Ogre::Vector2(pReal[0], pReal[1]);
					}
					break;
				}
				vbuf->unlock();				
			}
			next_offset += vertex_data->vertexCount;
		}
		if (indices) { //indices
			Ogre::IndexData* index_data = submesh->indexData;
			size_t numTris = index_data->indexCount / 3;
			Ogre::HardwareIndexBufferSharedPtr ibuf = index_data->indexBuffer;
			bool use32bitindexes = (ibuf->getType() == Ogre::HardwareIndexBuffer::IT_32BIT);
			unsigned long*  pLong = static_cast<unsigned long*>(ibuf->lock(Ogre::HardwareBuffer::HBL_READ_ONLY));
			unsigned short* pShort = reinterpret_cast<unsigned short*>(pLong);
			size_t offset = (submesh->useSharedVertices)? shared_offset : current_offset;
			if ( use32bitindexes ) {
				for ( size_t k = 0; k < numTris*3; ++k)
					indices[index_offset++] = pLong[k] + static_cast<unsigned long>(offset);
			}
			else {
				for ( size_t k = 0; k < numTris*3; ++k)
					indices[index_offset++] = static_cast<unsigned long>(pShort[k]) + static_cast<unsigned long>(offset);
			}
			ibuf->unlock();
		}
		current_offset = next_offset;
	}
}

//Gilles Cadet (August 2009)
//todo: check all array deletions
OgreEntityData::~OgreEntityData()
{
	if (vertices)
		delete [] vertices;
	if (indices)
		delete [] indices;
	if (tex_coords) 
		delete [] tex_coords;	
}