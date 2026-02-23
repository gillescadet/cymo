//!Gilles Cadet (July 2009)

#include "cymo_precompiler.h"

#include "cymo_debug.h"
#include "cymo_world_engine.h"

#include <QApplication>
#include <QEvent>
#include <QMouseEvent>
#include <QtDebug>
#include <QObject>

#ifdef CYMO_DEBUG

class MyApplication : public QApplication
{
public:
	MyApplication(int &argc, char **argv) : QApplication(argc, argv)
	{
		_prepare(); 
	}

public:
	bool notify(QObject *o, QEvent *e)
	{
		if (CYMO::Debug::is_created()) {
			CYMO::Debug *d = CYMO::Debug::instance();
			if (o == d->observer()) {			
				//pre filter
				switch(e->type()) 
				{
				case QEvent::ToolTip:
				case QEvent::ToolTipChange:
				case 1000:
					return QApplication::notify(o, e);
				}
				d->trace(QString().number(e->type()) + ": " + _events.value(e->type(), "???"));
				//post filter
				switch(e->type()) 
				{				
				case QEvent::DynamicPropertyChange:
					d->trace("Property " + static_cast<QDynamicPropertyChangeEvent *>(e)->propertyName());
					break;
				case QEvent::MouseMove:
					if (static_cast<QMouseEvent *>(e)->modifiers() & Qt::ShiftModifier)
						d->trace("MOVE");
				case QEvent::MouseButtonDblClick:
				case QEvent::MouseButtonPress:
				case QEvent::MouseButtonRelease:
					QMouseEvent *mouse_event = static_cast<QMouseEvent *>(e);
					d->trace("Pos " + QString().number(mouse_event->pos().x()) + ", " + QString().number(mouse_event->pos().y()));
					d->trace("Button " + QString().number(mouse_event->button()) + 
						", buttons " + QString().number(mouse_event->buttons()) +
						", mods " + QString().number(mouse_event->modifiers(), 16));;
					break;
				}
			}
		}
		return QApplication::notify(o, e);
	}

private:
	void _prepare();

private:
	QHash<int, QString> _events;

};

void MyApplication::_prepare()
{
	_events.insert(0, "None");
	_events.insert(130, "AccessibilityDescription");
	_events.insert(119, "AccessibilityHelp");
	_events.insert(86, "AccessibilityPrepare");
	_events.insert(114, "ActionAdded");
	_events.insert(113, "ActionChanged");
	_events.insert(115, "ActionRemoved");
	_events.insert(99, "ActivationChange");
	_events.insert(121, "ApplicationActivate");
	_events.insert(121, "ApplicationActivated");
	_events.insert(122, "ApplicationDeactivate");
	_events.insert(36, "ApplicationFontChange");
	_events.insert(37, "ApplicationLayoutDirectionChange");
	_events.insert(38, "ApplicationPaletteChange");
	_events.insert(35, "ApplicationWindowIconChange");
	_events.insert(200, "CloseSoftwareInputPanel");
	_events.insert(68, "ChildAdded");
	_events.insert(70, "ChildInserted");
	_events.insert(69, "ChildPolished");
	_events.insert(71, "ChildRemoved");
	_events.insert(40, "Clipboard");
	_events.insert(19, "Close");
	_events.insert(178, "ContentsRectChange");
	_events.insert(82, "ContextMenu");
	_events.insert(183, "CursorChange");
	_events.insert(52, "DeferredDelete");
	_events.insert(60, "DragEnter");
	_events.insert(62, "DragLeave");
	_events.insert(61, "DragMove");
	_events.insert(63, "Drop");
	_events.insert(98, "EnabledChange");
	_events.insert(10, "Enter");
	_events.insert(150, "EnterEditFocus");
	_events.insert(124, "EnterWhatsThisMode");
	_events.insert(116, "FileOpen");
	_events.insert(8, "FocusIn");
	_events.insert(9, "FocusOut");
	_events.insert(97, "FontChange");
	_events.insert(188, "GrabKeyboard");
	_events.insert(186, "GrabMouse");
	_events.insert(159, "GraphicsSceneContextMenu");
	_events.insert(164, "GraphicsSceneDragEnter");
	_events.insert(166, "GraphicsSceneDragLeave");
	_events.insert(165, "GraphicsSceneDragMove");
	_events.insert(167, "GraphicsSceneDrop");
	_events.insert(163, "GraphicsSceneHelp");
	_events.insert(160, "GraphicsSceneHoverEnter");
	_events.insert(162, "GraphicsSceneHoverLeave");
	_events.insert(161, "GraphicsSceneHoverMove");
	_events.insert(158, "GraphicsSceneMouseDoubleClick");
	_events.insert(155, "GraphicsSceneMouseMove");
	_events.insert(156, "GraphicsSceneMousePress");
	_events.insert(157, "GraphicsSceneMouseRelease");
	_events.insert(182, "GraphicsSceneMove");
	_events.insert(181, "GraphicsSceneResize");
	_events.insert(168, "GraphicsSceneWheel");
	_events.insert(18, "Hide");
	_events.insert(27, "HideToParent");
	_events.insert(127, "HoverEnter");
	_events.insert(128, "HoverLeave");
	_events.insert(129, "HoverMove");
	_events.insert(96, "IconDrag");
	_events.insert(101, "IconTextChange");
	_events.insert(83, "InputMethod");
	_events.insert(6, "KeyPress");
	_events.insert(7, "KeyRelease");
	_events.insert(89, "LanguageChange");
	_events.insert(90, "LayoutDirectionChange");
	_events.insert(76, "LayoutRequest");
	_events.insert(11, "Leave");
	_events.insert(151, "LeaveEditFocus");
	_events.insert(125, "LeaveWhatsThisMode");
	_events.insert(88, "LocaleChange");
	_events.insert(176, "NonClientAreaMouseButtonDblClick");
	_events.insert(174, "NonClientAreaMouseButtonPress");
	_events.insert(175, "NonClientAreaMouseButtonRelease");
	_events.insert(173, "NonClientAreaMouseMove");
	_events.insert(177, "MacSizeChange");
	_events.insert(153, "MenubarUpdated");
	_events.insert(43, "MetaCall");
	_events.insert(102, "ModifiedChange");
	_events.insert(4, "MouseButtonDblClick");
	_events.insert(2, "MouseButtonPress");
	_events.insert(3, "MouseButtonRelease");
	_events.insert(5, "MouseMove");
	_events.insert(109, "MouseTrackingChange");
	_events.insert(13, "Move");
	_events.insert(12, "Paint");
	_events.insert(39, "PaletteChange");
	_events.insert(131, "ParentAboutToChange");
	_events.insert(21, "ParentChange");
	_events.insert(75, "Polish");
	_events.insert(74, "PolishRequest");
	_events.insert(123, "QueryWhatsThis");
	_events.insert(199, "RequestSoftwareInputPanel");
	_events.insert(14, "Resize");
	_events.insert(117, "Shortcut");
	_events.insert(51, "ShortcutOverride");
	_events.insert(17, "Show");
	_events.insert(26, "ShowToParent");
	_events.insert(50, "SockAct");
	_events.insert(192, "StateMachineSignal");
	_events.insert(193, "StateMachineWrapped");
	_events.insert(112, "StatusTip");
	_events.insert(100, "StyleChange");
	_events.insert(87, "TabletMove");
	_events.insert(92, "TabletPress");
	_events.insert(93, "TabletRelease");
	_events.insert(94, "OkRequest");
	_events.insert(171, "TabletEnterProximity");
	_events.insert(172, "TabletLeaveProximity");
	_events.insert(1, "Timer");
	_events.insert(120, "ToolBarChange");
	_events.insert(110, "ToolTip");
	_events.insert(184, "ToolTipChange");
	_events.insert(189, "UngrabKeyboard");
	_events.insert(187, "UngrabMouse");
	_events.insert(78, "UpdateLater");
	_events.insert(77, "UpdateRequest");
	_events.insert(111, "WhatsThis");
	_events.insert(118, "WhatsThisClicked");
	_events.insert(31, "Wheel");
	_events.insert(132, "WinEventAct");
	_events.insert(24, "WindowActivate");
	_events.insert(103, "WindowBlocked");
	_events.insert(25, "WindowDeactivate");
	_events.insert(34, "WindowIconChange");
	_events.insert(105, "WindowStateChange");
	_events.insert(33, "WindowTitleChange");
	_events.insert(104, "WindowUnblocked");
	_events.insert(126, "ZOrderChange");
	_events.insert(169, "KeyboardLayoutChange");
	_events.insert(170, "DynamicPropertyChange");
	_events.insert(194, "TouchBegin");
	_events.insert(195, "TouchUpdate");
	_events.insert(196, "TouchEnd");
	_events.insert(203, "WinIdChange");
	_events.insert(198, "Gesture");
	_events.insert(202, "GestureOverride");
}

#endif

bool qt_sendSpontaneousEvent(QObject *object, QEvent *event)
{ 
	 return QCoreApplication::sendSpontaneousEvent(object, event);
}

int main(int argc, char *argv[])
{	
	//QApplication::setStyle("plastique");
#ifdef CYMO_DEBUG	
	//Gilles Cadet (December 2009)
	//HACK: must be removed after test
	//QApplication app(argc, argv);		
	MyApplication app(argc, argv);
	CYMO::Debug::instance();
#else
	QApplication app(argc, argv);
#endif
	CYMO::WorldEngine *we = CYMO::WorldEngine::create();
	if (!we->start()) {
		qCritical() << "Unable to start world engine";
		return -1;
	}
	return app.exec();
}