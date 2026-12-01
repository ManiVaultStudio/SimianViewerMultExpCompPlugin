#pragma once

#include <ViewPlugin.h>

#include "SimianViewerMultExpCompOptionsAction.h"
#include "SimianViewerMultExpCompWidget.h"

#include <string>

namespace mv
{
class CoreInterface;
class DatasetEvent;
} // namespace mv

/** View plugin that hosts the multi-species expression comparison chart. */
class SimianViewerMultExpCompPlugin : public mv::plugin::ViewPlugin
{
	Q_OBJECT

public:
	explicit SimianViewerMultExpCompPlugin(const mv::plugin::PluginFactory* factory);
	~SimianViewerMultExpCompPlugin() override;

	void init() override;
	void onDataEvent(mv::DatasetEvent* dataEvent);
	mv::CoreInterface* getCore() { return _core; }
	SimianViewerMultExpCompWidget& getBarChartWidget() { return _viewer; }
	SimianViewerMultExpCompOptionsAction& getSimianViewerMultExpCompOptionsAction() { return _optionsAction; }

	/** Restore and save the plugin's action state. */
	void fromVariantMap(const QVariantMap& variantMap) override;
	QVariantMap toVariantMap() const override;

private:
	void publishSelectionSpecies1(std::string clusterName);
	void publishSelectionSpecies2(std::string clusterName);
	void clusterSelection(std::string clusterName);

	SimianViewerMultExpCompWidget _viewer;
	SimianViewerMultExpCompOptionsAction _optionsAction;
};

/** Factory registered by ManiVault to create this view. */
class SimianViewerMultExpCompPluginFactory : public mv::plugin::ViewPluginFactory
{
	Q_OBJECT
	Q_INTERFACES(mv::plugin::ViewPluginFactory mv::plugin::PluginFactory)
	Q_PLUGIN_METADATA(IID "nl.tudelft.SimianViewerMultExpCompPlugin" FILE "SimianViewerMultExpCompPlugin.json")

public:
	SimianViewerMultExpCompPluginFactory();
	~SimianViewerMultExpCompPluginFactory() override = default;

	mv::plugin::ViewPlugin* produce() override;
	mv::DataTypes supportedDataTypes() const override;
	mv::gui::PluginTriggerActions getPluginTriggerActions(const mv::Datasets& datasets) const override;
};
