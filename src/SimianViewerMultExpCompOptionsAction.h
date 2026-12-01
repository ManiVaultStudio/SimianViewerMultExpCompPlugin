#pragma once

#include <ClusterData/ClusterData.h>
#include <PointData/PointData.h>
#include <actions/Actions.h>
#include <actions/DatasetPickerAction.h>
#include <actions/OptionAction.h>
#include <actions/WidgetAction.h>

#include <QRadioButton>
#include <QString>
#include <QWidget>

#include <cstdint>
#include <map>
#include <string>
#include <vector>

class SimianViewerMultExpCompPlugin;
namespace mv
{
class CoreInterface;
class DatasetEvent;
} // namespace mv

/** Values used to build one cross-species cluster's chart row. */
struct speciesStorage
{
	std::string clusterName;
	std::string humandeStatsCount;
	std::string chimpdeStatsCount;
	std::string gorilladeStatsCount;
	std::string rhesusdeStatsCount;
	std::string marmosetdeStatsCount;
	std::string deStatsColor;
};

// Keep the legacy struct name while using a clearer alias internally.
using SpeciesStorage = speciesStorage;

/** ManiVault actions and settings that supply data and context to the chart. */
class SimianViewerMultExpCompOptionsAction : public mv::gui::WidgetAction
{
public:
	class deStatsDataset1SelectionAction : public mv::gui::WidgetAction
	{
	protected:
		class Widget : public mv::gui::WidgetActionWidget
		{
		public:
			Widget(QWidget* parent, deStatsDataset1SelectionAction* action);
		};

		QWidget* getWidget(QWidget* parent, const std::int32_t& widgetFlags) override
		{
			return new deStatsDataset1SelectionAction::Widget(parent, this);
		}

	public:
		explicit deStatsDataset1SelectionAction(SimianViewerMultExpCompOptionsAction& parent);

	private:
		SimianViewerMultExpCompOptionsAction& _SimianViewerMultExpCompOptionsAction;
	};

protected:
	class Widget : public mv::gui::WidgetActionWidget
	{
	public:
		Widget(QWidget* parent, SimianViewerMultExpCompOptionsAction* action);
	};

	QWidget* getWidget(QWidget* parent, const std::int32_t& widgetFlags) override
	{
		return new SimianViewerMultExpCompOptionsAction::Widget(parent, this);
	}

public:
	SimianViewerMultExpCompOptionsAction(SimianViewerMultExpCompPlugin& plugin, mv::CoreInterface* core);
	void onDataEvent(mv::DatasetEvent* dataEvent);

	deStatsDataset1SelectionAction& getdeStatsDataset1SelectionAction() { return _datasetSelectionAction; }
	mv::gui::StringAction& getGeneName() { return _geneNameAction; }
	mv::gui::DatasetPickerAction& getdeStatsDataset1SelectAction() { return _deStatsDataset1Action; }
	mv::gui::DatasetPickerAction& getdeStatsDataset2SelectAction() { return _deStatsDataset2Action; }
	mv::gui::StringAction& getSelectedCrossspeciescluster() { return _selectedCrossspeciescluster; }
	mv::gui::StringAction& getSpecies1Name() { return _species1Name; }
	mv::gui::StringAction& getSpecies2Name() { return _species2Name; }
	bool& getSelectedCrossspeciesclusterFlag() { return _selectedCrossspeciesclusterFlag; }
	mv::gui::OptionAction& getNeighborhoodAction() { return _neighborhoodAction; }
	mv::gui::ColorAction& getSelectionColorAction() { return _selectionColorAction; }
	QRadioButton& getRadioButtonforAllSpeciesGeneExpression() { return _radioButtonforAllSpeciesGeneExpression; }
	QRadioButton& getRadioButtonforHumandifferentialExpression() { return _radioButtonforHumandifferentialExpression; }

	void initLoader();

	/** Restore and save this action's state. */
	void fromVariantMap(const QVariantMap& variantMap) override;
	QVariantMap toVariantMap() const override;

private:
	void updateData();
	void extractGeneDimensions(std::vector<QString>* geneNames, std::vector<float>* geneColumn,
							   mv::Dataset<Points> deStatsDataset);

protected:
	SimianViewerMultExpCompPlugin& _plugin;
	mv::CoreInterface* _core;
	deStatsDataset1SelectionAction _datasetSelectionAction;
	mv::gui::OptionAction _neighborhoodAction;
	std::map<std::string, SpeciesStorage> _expressionCounts;
	mv::gui::DatasetPickerAction _allCrossSpeciesDatasets;
	mv::Dataset<Points> _humanDEDataset;
	mv::Dataset<Points> _chimpDEDataset;
	mv::Dataset<Points> _gorillaDEDataset;
	mv::Dataset<Points> _rhesusDEDataset;
	mv::Dataset<Points> _marmosetDEDataset;
	mv::gui::DatasetPickerAction _deStatsDataset1Action;
	mv::gui::DatasetPickerAction _deStatsDataset2Action;
	mv::Dataset<Clusters> _humanClusterDataset;
	mv::Dataset<Clusters> _chimpClusterDataset;
	mv::Dataset<Clusters> _gorillaClusterDataset;
	mv::Dataset<Clusters> _rhesusClusterDataset;
	mv::Dataset<Clusters> _marmosetClusterDataset;
	mv::gui::StringAction _selectedCrossspeciescluster;
	mv::gui::StringAction _species1Name;
	mv::gui::StringAction _species2Name;
	bool _selectedCrossspeciesclusterFlag;
	mv::gui::ColorAction _selectionColorAction;
	mv::gui::StringAction _geneNameAction;
	QRadioButton _radioButtonforAllSpeciesGeneExpression;
	QRadioButton _radioButtonforHumandifferentialExpression;
};
