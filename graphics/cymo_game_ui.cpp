//Gilles Cadet (December 2009)

#include "cymo_game_ui.h"
#include "cymo_system.h"

using namespace CYMO;

GameUI::GameUI() :
_all_count(0),
_all_timing(0)
{
	connect(this, 
		SIGNAL(external_active_widget(const QString &, const QString &, const KeyValueList &)), 
		SLOT(_on_active_widget(const QString &, const QString &, const KeyValueList &)),
		Qt::QueuedConnection);
	connect(this, 
		SIGNAL(external_create_widget(const QString &, const KeyValueList &)), 
		SLOT(_on_create_widget(const QString &, const KeyValueList &)),
		Qt::QueuedConnection);
	connect(this, 
		SIGNAL(external_destroy_widget(const QString &)), 
		SLOT(_on_destroy_widget(const QString &)),
		Qt::QueuedConnection);
	connect(this, 
		SIGNAL(external_post_event(const QString &, QEvent *)), 
		SLOT(_on_post_event(const QString &, QEvent *)),
		Qt::QueuedConnection);
	_current_bench_timing = _benches.end();
}

GameUI::~GameUI()
{
}

void GameUI::active_widget(const QString &name, const QString &action, const KeyValueList &keys)
{
	emit external_active_widget(name, action, keys);
}

void GameUI::create_widget(const QString &name, const KeyValueList &keys)
{
	emit external_create_widget(name, keys);
}	
	
void GameUI::destroy_widget(const QString &name)
{
	emit external_destroy_widget(name);
}

void GameUI::attach_widgets()
{
	emit attach();
}

void GameUI::detach_widgets()
{
	emit detach();
}

void GameUI::post_event(const QString &name, QEvent *event)
{
	emit external_post_event(name, event);
}

void GameUI::_end_bench()
{
	if (_current_bench_timing != _benches.end()) {
		const int timing = sys->elapsed_time() - _current_bench_start_time;
		_current_bench_timing.value() += timing;
		_all_timing += timing;
	}
}

void GameUI::_start_bench(const QString &widget, const QString &action)
{
	_current_bench_start_time = sys->elapsed_time();
	//count
	const QString action_count = widget + "::" + action + "() count";	
	QHash<QString, int>::iterator current_bench_count = _benches.find(action_count);
	if (current_bench_count == _benches.end())
		_benches.insert(action_count, 1); //first call
	else
		current_bench_count.value()++; //new call
	_all_count++;
	//timing
	const QString action_timing = widget + "::" + action + "() timing";
	_current_bench_timing = _benches.find(action_timing);	
	if (_current_bench_timing == _benches.end())
		_current_bench_timing = _benches.insert(action_timing, 0); //first call
}

void GameUI::get_stats(KeyValueList &stats)
{
	stats.insert("all count", qNum(_all_count));
	stats.insert("all timing", qNum(_all_timing));
	for (QHash<QString, int>::iterator it = _benches.begin(); it != _benches.end(); ++it) {
		if (it.value())
			stats.insert(it.key(), qNum(it.value()));
		it.value() = 0; //rest value
	}
	_all_count = 0;
	_all_timing = 0;
	_current_bench_timing = _benches.end();
}