#include "SimianViewerMultExpCompPlugin.h"

#include <ClusterData/ClusterData.h>
#include <PointData/PointData.h>
#include <QHBoxLayout>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>
#include <actions/PluginTriggerAction.h>
#include <event/Event.h>

#include <cstdint>
#include <vector>

using namespace mv;

SimianViewerMultExpCompPlugin::SimianViewerMultExpCompPlugin(const mv::plugin::PluginFactory* factory)
	: mv::plugin::ViewPlugin(factory), _optionsAction(*this, _core)
{
	setSerializationName("SimianViewerMultExpComp");
}

SimianViewerMultExpCompPlugin::~SimianViewerMultExpCompPlugin() = default;

void SimianViewerMultExpCompPlugin::init()
{
	connect(&_viewer, &SimianViewerMultExpCompWidget::widgetInitialized, &_optionsAction,
			&SimianViewerMultExpCompOptionsAction::initLoader);

	_viewer.setPage(":/SimianViewerMultExpComp/SimianViewerMultExpComp_viewer/SimianViewerMultExpComp_viewer.html",
					"qrc:/SimianViewerMultExpComp/SimianViewerMultExpComp_viewer/");
	_viewer.setContentsMargins(0, 0, 0, 0);
	_viewer.layout()->setContentsMargins(0, 0, 0, 0);

	connect(&_viewer, &SimianViewerMultExpCompWidget::passSelectionSpecies1ToQt, this,
			&SimianViewerMultExpCompPlugin::publishSelectionSpecies1);
	connect(&_viewer, &SimianViewerMultExpCompWidget::passSelectionSpecies2ToQt, this,
			&SimianViewerMultExpCompPlugin::publishSelectionSpecies2);
	connect(&_viewer, &SimianViewerMultExpCompWidget::crossspeciesclusterSelection, this,
			&SimianViewerMultExpCompPlugin::clusterSelection);

	auto* toolbar = new QWidget();
	auto* toolbarLayout = new QHBoxLayout(toolbar);
	toolbarLayout->setContentsMargins(0, 0, 0, 0);
	toolbarLayout->setSpacing(0);
	toolbar->setAutoFillBackground(true);
	toolbarLayout->addWidget(&_optionsAction.getRadioButtonforAllSpeciesGeneExpression());
	toolbarLayout->addWidget(&_optionsAction.getRadioButtonforHumandifferentialExpression());
	toolbarLayout->addStretch(0);

	auto* layout = new QVBoxLayout();
	layout->setContentsMargins(0, 0, 0, 0);
	layout->setSpacing(0);
	layout->addWidget(toolbar);
	layout->addWidget(&_viewer, 1);
	getWidget().setLayout(layout);
}

void SimianViewerMultExpCompPlugin::onDataEvent(mv::DatasetEvent*)
{
	// Retained for compatibility; selection changes are handled by the chart bridge.
}

void SimianViewerMultExpCompPlugin::publishSelectionSpecies1(std::string clusterName)
{
	const auto dataset = _optionsAction.getdeStatsDataset1SelectAction().getCurrentDataset();
	const auto clusters = mv::data().getDataset<Clusters>(dataset.getDatasetId());
	std::vector<std::uint32_t> selectedIndices;

	for (const auto& cluster : clusters->getClusters())
	{
		if (cluster.getName() == QString::fromStdString(clusterName))
		{
			for (const auto& index : cluster.getIndices())
				selectedIndices.push_back(index);
		}
	}

	clusters->getParent()->setSelectionIndices(selectedIndices);
	events().notifyDatasetDataSelectionChanged(clusters->getParent());
}

void SimianViewerMultExpCompPlugin::clusterSelection(std::string clusterName)
{
	_optionsAction.getSelectedCrossspeciesclusterFlag() = false;
	_optionsAction.getSelectedCrossspeciescluster().setString(QString::fromStdString(clusterName));
}

void SimianViewerMultExpCompPlugin::publishSelectionSpecies2(std::string clusterName)
{
	const auto dataset = _optionsAction.getdeStatsDataset2SelectAction().getCurrentDataset();
	const auto clusters = mv::data().getDataset<Clusters>(dataset.getDatasetId());
	std::vector<std::uint32_t> selectedIndices;

	for (const auto& cluster : clusters->getClusters())
	{
		if (cluster.getName() == QString::fromStdString(clusterName))
		{
			for (const auto& index : cluster.getIndices())
				selectedIndices.push_back(index);
		}
	}

	clusters->getParent()->setSelectionIndices(selectedIndices);
	events().notifyDatasetDataSelectionChanged(clusters->getParent());
}

void SimianViewerMultExpCompPlugin::fromVariantMap(const QVariantMap& variantMap)
{
	mv::plugin::ViewPlugin::fromVariantMap(variantMap);
	_optionsAction.fromParentVariantMap(variantMap);
}

QVariantMap SimianViewerMultExpCompPlugin::toVariantMap() const
{
	auto variantMap = mv::plugin::ViewPlugin::toVariantMap();
	_optionsAction.insertIntoVariantMap(variantMap);
	return variantMap;
}

SimianViewerMultExpCompPluginFactory::SimianViewerMultExpCompPluginFactory()
{
	setIconByName("chart-bar");
}

mv::plugin::ViewPlugin* SimianViewerMultExpCompPluginFactory::produce()
{
	return new SimianViewerMultExpCompPlugin(this);
}

mv::DataTypes SimianViewerMultExpCompPluginFactory::supportedDataTypes() const
{
	return {};
}

mv::gui::PluginTriggerActions SimianViewerMultExpCompPluginFactory::getPluginTriggerActions(
	const mv::Datasets& datasets) const
{
	mv::gui::PluginTriggerActions actions;
	if (!mv::plugin::PluginFactory::areAllDatasetsOfTheSameType(datasets, PointType) || datasets.count() == 0 ||
		datasets.first()->getDataType() != PointType)
		return actions;

	const auto getInstance = [this]() -> SimianViewerMultExpCompPlugin*
	{ return dynamic_cast<SimianViewerMultExpCompPlugin*>(plugins().requestViewPlugin(getKind())); };

	actions << new mv::gui::PluginTriggerAction(
		const_cast<SimianViewerMultExpCompPluginFactory*>(this), this, "SimianViewerMultExpComp viewer",
		"Load dataset in SimianViewerMultExpComp viewer", mv::util::StyledIcon("chart-bar"),
		[getInstance, datasets](mv::gui::PluginTriggerAction&)
		{
			for (auto dataset : datasets)
				getInstance()->loadData(Datasets({dataset}));
		});

	return actions;
}
