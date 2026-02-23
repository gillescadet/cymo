//Gilles Cadet (November 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
//OGRE_END

#include "cymo_title_screen.h"

#include "cymo_canvas.h"
#include "cymo_canvas_manager.h"
#include "cymo_world.h"
#include "cymo_world_ui.h"

#include <QEvent>
#include <QPainter>

using namespace CYMO;

//#define _BLUE_THEME
#define _METAL_THEME
#define _OPAQUE_THEME

//TitleScreen

TitleScreen::TitleScreen(const QString &name, Ogre::Entity *entity, QSize title_size, const QString &custom_material) : Screen(name, entity, false, custom_material),
_size(title_size),
_repaint_delay(0.050f),
_dirty(true),
_focus(false),
_title(name)
{	
	_repaint_time = rand() * _repaint_delay / RAND_MAX;
	_canvas_id = CanvasManager::instance()->create_canvas(title_size);
	_canvas = CanvasManager::instance()->canvas(_canvas_id);
}

TitleScreen::~TitleScreen()
{
	CanvasManager::instance()->destroy_canvas(_canvas_id);
}

void TitleScreen::set_title(const QString &title, bool adjust)
{
	if (_title != title) {
		_title = title;
		_dirty = true;
	}
	_adjust = adjust;
}

void TitleScreen::update(float delta_time)
{
	if (!entity()->isVisible())
		return;
	_repaint_time += delta_time;
	if (_repaint_time >= _repaint_delay && _dirty) {
		_repaint_time = 0;
		_paint();
		_dirty = false;
	}
	unsigned char *image = _canvas->get_image();
	if (image) {		
		OgreDynamicTexture *texture = select_texture(_size, true);
		texture->update(image);
		_canvas->release_image();
	}
}

bool TitleScreen::event(QEvent* event)
{
	switch (event->type()) {
		case QEvent::FocusIn:
			{
				_focus = true;
				_dirty = true;
				break;
			}
		case QEvent::FocusOut: 
			{
				_focus = false;
				_dirty = true;
				break;
			}
		case QEvent::Enter:
		case QEvent::Leave:
			{
				break;
			}
		case QEvent::KeyPress: 
		case QEvent::KeyRelease: 
			{
				break;
			}
		case QEvent::MouseButtonPress:
			{
				break;
			}
		case QEvent::MouseButtonRelease:		
			{
				break;
			}
		case QEvent::MouseButtonDblClick:
			{
				break;
			}
		case QEvent::MouseMove:
			{
				break;
			}
		case QEvent::Wheel:
			{
				break;
			}
	}
	return Screen::event(event);
}

void TitleScreen::_paint()
{
	if (!entity()->isVisible())
		return;
	QPainter *painter = _canvas->begin_draw();
	const QRect full_rect(0, 0, _size.width(), _size.height());
	//rendering options
	painter->setRenderHint(QPainter::Antialiasing, true);
	painter->setRenderHint(QPainter::TextAntialiasing, true);
	painter->setCompositionMode(QPainter::CompositionMode_Source);
	//transparent background
	painter->fillRect(full_rect, QColor(255, 255, 255, 0));
	//font
	QFont f;
	f.setPixelSize(16);
	f.setBold(true);
	painter->setFont(f);
	QRect title_rect = full_rect;
	title_rect.adjust(10, 10, -10, -10);
	int align_flags = Qt::AlignTop | Qt::AlignHCenter | Qt::TextWordWrap;
	if (_adjust) {
		align_flags = Qt::AlignCenter | Qt::TextWordWrap;
		QRect writable_rect = title_rect;
		title_rect = painter->fontMetrics().boundingRect(writable_rect, align_flags, _title);
		if (title_rect.width() > writable_rect.width() || title_rect.height() > writable_rect.height()) { //need to reduce pixel size
			f.setPixelSize(12);
			painter->setFont(f);
			title_rect = painter->fontMetrics().boundingRect(writable_rect, align_flags, _title);
		}
	}
#ifdef _OPAQUE_THEME
	const float alpha = 255;
#else
	const float alpha = 200;
#endif
	//round rect
#ifdef _BLUE_THEME
	painter->setBrush(QColor(0, 85, 255, alpha));
#endif
#ifdef _METAL_THEME
	painter->setBrush(QColor(204, 204, 204, alpha));
#endif
#ifdef _OPAQUE_THEME
	painter->setBrush(QColor(255, 255, 255, alpha));
#endif
	QPen p;
	if (_focus)
		p.setColor(Qt::green);
	else
#ifdef _BLUE_THEME
		p.setColor(Qt::white);
#endif
#ifdef _METAL_THEME
	p.setColor(QColor(230, 230, 230, alpha));
#endif
#ifdef _OPAQUE_THEME
	p.setColor(QColor(128, 128, 128, alpha));
#endif
	p.setWidth(3);
	painter->setPen(p);
	painter->drawRoundedRect(QRect(title_rect.left()-8, title_rect.top()-8, title_rect.width()+16, title_rect.height()+16), 8, 8);
	//text
#ifdef _BLUE_THEME
	painter->setPen(QColor(255, 255, 255, 255));
#endif
#ifdef _METAL_THEME
	painter->setPen(QColor(0, 0, 0, 255));
#endif
#ifdef _OPAQUE_THEME
	painter->setPen(QColor(0, 0, 0, 255));
#endif
	painter->drawText(title_rect, align_flags, _title);
	_canvas->end_draw();
}
