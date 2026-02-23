//Gilles Cadet (December 2009)

#include "cymo_canvas_manager.h"

#include "cymo_canvas.h"

using namespace CYMO;

//CanvasManager

template<>
CanvasManager *Singleton<CanvasManager>::_instance = NULL;

CanvasManager::CanvasManager() : _free_canvas_id(0)
{
}

CanvasManager::~CanvasManager()
{
	for (int i = 0; i < _canvas_vector.size(); i++)
		if (_canvas_vector[i])
			delete _canvas_vector[i];
}

int CanvasManager::create_canvas(QSize size)
{
	QMutexLocker l(&_mutex);
	int free_id = -1;
	for (int i = _free_canvas_id; i < _canvas_vector.size(); i++) {
		if (!_canvas_vector[i]) {
			free_id = i;
			break;
		}
	}
	if (free_id < 0) {
		_free_canvas_id = _canvas_vector.size();
		_canvas_vector.append(NULL);
		free_id = _canvas_vector.size()-1;
	}
	_canvas_vector[free_id] = new Canvas(free_id, size);
	return free_id;
}

void CanvasManager::destroy_canvas(int canvas_id)
{
	QMutexLocker l(&_mutex);
	Q_ASSERT_X(canvas_id >= 0 && canvas_id < _canvas_vector.size(), "CanvasManager::destroy_canvas", "bad id");
	delete _canvas_vector[canvas_id];
	_canvas_vector[canvas_id] = NULL;
	_free_canvas_id = __min(_free_canvas_id, canvas_id);
}

Canvas *CanvasManager::canvas(int canvas_id)
{
	QMutexLocker l(&_mutex);
	if (canvas_id >= 0 && canvas_id < _canvas_vector.size())
		return _canvas_vector[canvas_id];
	return NULL;
}

Canvas *CanvasManager::get_most_recently_used(QVector<int> canvas_ids)
{
	QMutexLocker l(&_mutex);
	int last_draw = 0;
	Canvas *more_recent = NULL;
	for (int i = 0; i < canvas_ids.size(); i++) {
		const int id = canvas_ids[i];
		if (id >= 0 && id < _canvas_vector.size() && _canvas_vector[id]->_last_draw > last_draw) {
			last_draw = _canvas_vector[id]->_last_draw;
			more_recent = _canvas_vector[id];
		}
	}
	return more_recent;
}