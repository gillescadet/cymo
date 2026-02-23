//Gilles Cadet (August 2009)

#ifndef CYMO_TREE_MODEL_H
#define CYMO_TREE_MODEL_H

#include "cymo_core.h"

#include <QAbstractItemModel>
#include <QVariant>

class QModelIndex;

namespace CYMO
{
	class TreeItem;

	//TreeModel
	class CYMO_CORE_API TreeModel : public QAbstractItemModel
	{
		Q_OBJECT

	public:
		TreeModel(TreeItem *root_item, QObject *parent = 0);
		virtual ~TreeModel();

	public: //overided QAbstractItemModel
		QVariant data(const QModelIndex &index, int role) const;
		Qt::ItemFlags flags(const QModelIndex &index) const;
		QVariant headerData(int section, Qt::Orientation orientation,
			int role = Qt::DisplayRole) const;
		QModelIndex index(int row, int column,
			const QModelIndex &parent = QModelIndex()) const;
		QModelIndex parent(const QModelIndex &index) const;
		int rowCount(const QModelIndex &parent = QModelIndex()) const;
		int columnCount(const QModelIndex &parent = QModelIndex()) const;

	protected:
		TreeItem *_rootItem;
	};

}

#endif //CYMO_TREE_MODEL_H