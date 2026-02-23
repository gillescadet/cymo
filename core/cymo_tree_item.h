//Gilles Cadet (August 2009)

#ifndef CYMO_TREE_ITEM_H
#define CYMO_TREE_ITEM_H

#include "cymo_core.h"

#include <QList>
#include <QVariant>

namespace CYMO
{

	//TreeItem
	class CYMO_CORE_API TreeItem
	{
	public:
		TreeItem(const QList<QVariant> &data, TreeItem *parent = 0);
		virtual ~TreeItem();

	public:
		void appendChild(TreeItem *child);
		TreeItem *child(int row);
		int childCount() const;
		int columnCount() const;
		QVariant data(int column) const;
		TreeItem *parent();
		int row() const;		

	private:
		QList<TreeItem*> _childItems;
		QList<QVariant> _itemData;
		TreeItem *_parentItem;
	};

}

#endif //CYMO_TREE_ITEM_H