#include "SimianViewerMultExpCompOptionsAction.h"
#include "SimianViewerMultExpCompPlugin.h"
#include <QColor>
#include <QComboBox>
#include <QFormLayout>
#include <QStringList>

#include <algorithm>
#include <cstring>
#include <string>
using namespace mv;
using namespace mv::gui;

// Retain the CoreInterface pointer for derived actions that need core-level services.
SimianViewerMultExpCompOptionsAction::SimianViewerMultExpCompOptionsAction(SimianViewerMultExpCompPlugin& plugin,
																		   mv::CoreInterface* core)
	: WidgetAction(&plugin, "SimianViewerMultExpCompPlugin"), _plugin(plugin), _core(core),
	  _datasetSelectionAction(*this), _neighborhoodAction(this, "Neighborhood"),
	  _allCrossSpeciesDatasets(this, "All cross-species datasets"), _deStatsDataset1Action(this, "DE Dataset1"),
	  _deStatsDataset2Action(this, "DE Dataset2"), _selectedCrossspeciescluster(this, "Selected CrossSpecies Cluster"),
	  _species1Name(this, "Species1Name"), _species2Name(this, "Species2Name"),
	  _selectionColorAction(this, "Selection color"), _geneNameAction(this, "SelectedID")
{
	setSerializationName("SimianViewerMultExpCompPyramidSettings");
	_species1Name.setSerializationName("Species1Name");
	_species2Name.setSerializationName("Species2Name");
	_radioButtonforAllSpeciesGeneExpression.setText("Gene expression: all species");
	_radioButtonforHumandifferentialExpression.setText("Differential expression: human vs other species");
	_radioButtonforAllSpeciesGeneExpression.setChecked(true);
	_radioButtonforHumandifferentialExpression.setChecked(false);
	_geneNameAction.setSerializationName("Gene");
	_deStatsDataset1Action.setSerializationName("Species1(X-axis)");
	_deStatsDataset2Action.setSerializationName("Species2(Y-axis)");
	_selectedCrossspeciescluster.setSerializationName("Selected CrossSpecies Cluster");
	_neighborhoodAction.setSerializationName("Neighborhood");
	_selectionColorAction.setSerializationName("SelectionColor");
	// Restrict the pickers to the datasets used by this comparison view.
	_allCrossSpeciesDatasets.setFilterFunction(
		[this](const Dataset<DatasetImpl>& dataset) -> bool
		{
			if (dataset->getDataType() == ClusterType)
			{
				std::string str1 = dataset->getGuiName().toStdString();
				std::string str2 = "cross_species_cluster";

				if (strstr(str1.c_str(), str2.c_str()))
					return true;
			}

			return false;
		});

	_deStatsDataset1Action.setFilterFunction(
		[this](const Dataset<DatasetImpl>& dataset) -> bool
		{
			if (dataset->getDataType() == PointType)
			{
				std::string str1 = dataset->getGuiName().toStdString();
				std::string str2 = "DE_Statistics";

				if (strstr(str1.c_str(), str2.c_str()))
					return true;
			}

			return false;
		});

	_deStatsDataset2Action.setFilterFunction(
		[this](const Dataset<DatasetImpl>& dataset) -> bool
		{
			if (dataset->getDataType() == PointType)
			{
				std::string str1 = dataset->getGuiName().toStdString();
				std::string str2 = "DE_Statistics";

				if (strstr(str1.c_str(), str2.c_str()))
					return true;
			}

			return false;
		});

	_geneNameAction.setString("A1BG");
	_species1Name.setString("Species1");
	_species2Name.setString("Species2");
	_selectedCrossspeciesclusterFlag = true;
	_selectedCrossspeciescluster.setString("");
	_neighborhoodAction.setDefaultWidgetFlags(OptionAction::ComboBox);
	_neighborhoodAction.initialize(
		QStringList({"Non-neuronal cells", "IT-projecting excitatory", "Non-IT-projecting excitatory",
					 "CGE-derived inhibitory", "MGE-derived inhibitory"}),
		"CGE-derived inhibitory");

	const auto updateGeneName = [this]() -> void { updateData(); };

	const auto updateSelectionColor = [this]() -> void
	{
		if (_selectionColorAction.getColor().isValid())
		{
			QColor color = _selectionColorAction.getColor();
			QString hexValueColor = "#" + QString::number(color.red(), 16).rightJustified(2, '0') +
									QString::number(color.green(), 16).rightJustified(2, '0') +
									QString::number(color.blue(), 16).rightJustified(2, '0');

			_plugin.getBarChartWidget().updateSelectionColor(hexValueColor);
		}
	};

	connect(&_selectionColorAction, &ColorAction::colorChanged, this, updateSelectionColor);

	const auto updateSelectedCrossspeciescluster = [this]() -> void
	{
		if (_selectedCrossspeciesclusterFlag)
		{
			_plugin.getBarChartWidget().setSelectedCrossspeciescluster(_selectedCrossspeciescluster.getString());
		}
		_selectedCrossspeciesclusterFlag = true;
	};

	const auto updateNeighborhood = [this]() -> void
	{
		if (_allCrossSpeciesDatasets.getDatasets().size() != 0 && _neighborhoodAction.getCurrentText() != "" &&
			_geneNameAction.getString() != "")
		{
			mv::Datasets filteredDatasets;
			for (auto dataset : _allCrossSpeciesDatasets.getDatasets())
			{
				std::string str1 = dataset->getGuiName().toStdString();
				std::string str2 = "_" + _neighborhoodAction.getCurrentText().toStdString() + "_cross_species_cluster";
				if (strstr(str1.c_str(), str2.c_str()))
				{
					filteredDatasets.append(dataset);
				}
			}

			if (filteredDatasets.size() != 0)
			{
				for (auto dataset : filteredDatasets)
				{
					std::string str1 = dataset->getGuiName().toStdString();
					std::string humanStr = "human";
					std::string chimpStr = "chimp";
					std::string gorillaStr = "gorilla";
					std::string rhesusStr = "rhesus";
					std::string marmosetStr = "marmoset";
					if (strstr(str1.c_str(), humanStr.c_str()))
					{
						const QString child_DE_Statistics_DatasetName = "DE_Statistics";
						_humanClusterDataset = dataset;
						const auto& childDatasets = _humanClusterDataset->getChildren({PointType});
						for (qsizetype i = 0; i < childDatasets.size(); ++i)
						{
							if (childDatasets[i]->getGuiName() == child_DE_Statistics_DatasetName)
							{
								_humanDEDataset = childDatasets[i];
							}
						}
					}
					else if (strstr(str1.c_str(), chimpStr.c_str()))
					{

						const QString child_DE_Statistics_DatasetName = "DE_Statistics";
						_chimpClusterDataset = dataset;
						const auto& childDatasets = _chimpClusterDataset->getChildren({PointType});
						for (qsizetype i = 0; i < childDatasets.size(); ++i)
						{
							if (childDatasets[i]->getGuiName() == child_DE_Statistics_DatasetName)
							{
								_chimpDEDataset = childDatasets[i];
							}
						}
					}
					else if (strstr(str1.c_str(), gorillaStr.c_str()))
					{
						const QString child_DE_Statistics_DatasetName = "DE_Statistics";
						_gorillaClusterDataset = dataset;
						const auto& childDatasets = _gorillaClusterDataset->getChildren({PointType});
						for (qsizetype i = 0; i < childDatasets.size(); ++i)
						{
							if (childDatasets[i]->getGuiName() == child_DE_Statistics_DatasetName)
							{
								_gorillaDEDataset = childDatasets[i];
							}
						}
					}
					else if (strstr(str1.c_str(), rhesusStr.c_str()))
					{
						const QString child_DE_Statistics_DatasetName = "DE_Statistics";
						_rhesusClusterDataset = dataset;
						const auto& childDatasets = _rhesusClusterDataset->getChildren({PointType});
						for (qsizetype i = 0; i < childDatasets.size(); ++i)
						{
							if (childDatasets[i]->getGuiName() == child_DE_Statistics_DatasetName)
							{
								_rhesusDEDataset = childDatasets[i];
							}
						}
					}
					else if (strstr(str1.c_str(), marmosetStr.c_str()))
					{
						const QString child_DE_Statistics_DatasetName = "DE_Statistics";
						_marmosetClusterDataset = dataset;
						const auto& childDatasets = _marmosetClusterDataset->getChildren({PointType});
						for (qsizetype i = 0; i < childDatasets.size(); ++i)
						{
							if (childDatasets[i]->getGuiName() == child_DE_Statistics_DatasetName)
							{
								_marmosetDEDataset = childDatasets[i];
							}
						}
					}
				}
			}
		}
		updateData();
	};

	const auto updateSpecies1Name = [this]() -> void
	{
		if (_species1Name.getString() != "")
		{
			_plugin.getBarChartWidget().setSpecies1(_species1Name.getString());
		}
	};
	const auto updateSpecies2Name = [this]() -> void
	{
		if (_species2Name.getString() != "")
		{
			_plugin.getBarChartWidget().setSpecies2(_species2Name.getString());
		}
	};
	connect(&_species1Name, &StringAction::stringChanged, this, updateSpecies1Name);
	connect(&_species2Name, &StringAction::stringChanged, this, updateSpecies2Name);
	connect(&_neighborhoodAction, &OptionAction::currentIndexChanged, this, updateNeighborhood);
	connect(&_geneNameAction, &StringAction::stringChanged, this, updateGeneName);
	connect(&_selectedCrossspeciescluster, &StringAction::stringChanged, this, updateSelectedCrossspeciescluster);

	const auto RadioButtonAllSpeciesGeneExpressionUpdate = [this]() -> void
	{
		_radioButtonforHumandifferentialExpression.setChecked(false);
		updateData();
	};
	connect(&_radioButtonforAllSpeciesGeneExpression, &QRadioButton::toggled, this,
			RadioButtonAllSpeciesGeneExpressionUpdate);

	const auto RadioButtonHumandifferentialExpression = [this]() -> void
	{
		_radioButtonforAllSpeciesGeneExpression.setChecked(false);
		updateData();
	};
	connect(&_radioButtonforHumandifferentialExpression, &QRadioButton::toggled, this,
			RadioButtonHumandifferentialExpression);
}

void SimianViewerMultExpCompOptionsAction::onDataEvent(mv::DatasetEvent*)
{
	// Retained for compatibility; dataset picker actions handle their own updates.
}

SimianViewerMultExpCompOptionsAction::Widget::Widget(
	QWidget* parent, SimianViewerMultExpCompOptionsAction* SimianViewerMultExpCompOptionsAction)
	: WidgetActionWidget(parent, SimianViewerMultExpCompOptionsAction)
{
}

// Rebuild the chart payload from the five species' DE and cluster datasets.
void SimianViewerMultExpCompOptionsAction::updateData()
{

	// Do not generate a partial comparison until all five species have both inputs.
	if (_marmosetDEDataset.getDatasetId() != "" && _rhesusDEDataset.getDatasetId() != "" &&
		_gorillaDEDataset.getDatasetId() != "" && _chimpDEDataset.getDatasetId() != "" &&
		_humanDEDataset.getDatasetId() != "" && _marmosetClusterDataset.getDatasetId() != "" &&
		_rhesusClusterDataset.getDatasetId() != "" && _gorillaClusterDataset.getDatasetId() != "" &&
		_chimpClusterDataset.getDatasetId() != "" && _humanClusterDataset.getDatasetId() != "")
	{
		// Extract the selected gene's values for each species before joining by cluster name.

		_expressionCounts.clear();
		auto geneNamesHuman = _humanDEDataset->getDimensionNames();
		auto geneNamesChimp = _chimpDEDataset->getDimensionNames();
		auto geneNamesGorilla = _gorillaDEDataset->getDimensionNames();
		auto geneNamesRhesus = _rhesusDEDataset->getDimensionNames();
		auto geneNamesMarmoset = _marmosetDEDataset->getDimensionNames();
		std::vector<float> geneColumnHuman;
		std::vector<float> geneColumnChimp;
		std::vector<float> geneColumnGorilla;
		std::vector<float> geneColumnRhesus;
		std::vector<float> geneColumnMarmoset;
		extractGeneDimensions(&geneNamesHuman, &geneColumnHuman, _humanDEDataset);
		extractGeneDimensions(&geneNamesChimp, &geneColumnChimp, _chimpDEDataset);
		extractGeneDimensions(&geneNamesGorilla, &geneColumnGorilla, _gorillaDEDataset);
		extractGeneDimensions(&geneNamesRhesus, &geneColumnRhesus, _rhesusDEDataset);
		extractGeneDimensions(&geneNamesMarmoset, &geneColumnMarmoset, _marmosetDEDataset);
		auto clusterListHuman = _humanClusterDataset->getClusters();
		auto clusterListChimp = _chimpClusterDataset->getClusters();
		auto clusterListGorilla = _gorillaClusterDataset->getClusters();
		auto clusterListRhesus = _rhesusClusterDataset->getClusters();
		auto clusterListMarmoset = _marmosetClusterDataset->getClusters();

		// Seed the result with human clusters, then add or fill rows from each other species.
		for (int i = 0; i < clusterListHuman.size(); i++)
		{
			SpeciesStorage tempStore;
			tempStore.clusterName = clusterListHuman.at(i).getName().toStdString();
			tempStore.humandeStatsCount = std::to_string(geneColumnHuman.at(i));
			tempStore.chimpdeStatsCount = std::to_string(0);
			tempStore.gorilladeStatsCount = std::to_string(0);
			tempStore.rhesusdeStatsCount = std::to_string(0);
			tempStore.marmosetdeStatsCount = std::to_string(0);
			tempStore.deStatsColor = clusterListHuman.at(i).getColor().name().toStdString();
			_expressionCounts.insert(
				std::pair<std::string, SpeciesStorage>(clusterListHuman.at(i).getName().toStdString(), tempStore));
		}
		for (int i = 0; i < clusterListChimp.size(); i++)
		{
			auto deStatsName = clusterListChimp.at(i).getName().toStdString();

			std::map<std::string, SpeciesStorage>::iterator it = _expressionCounts.find(deStatsName);
			if (it != _expressionCounts.end())
			{
				it->second.chimpdeStatsCount = std::to_string(geneColumnChimp.at(i));
			}
			else
			{
				SpeciesStorage tempStore;
				tempStore.clusterName = clusterListChimp.at(i).getName().toStdString();
				tempStore.chimpdeStatsCount = std::to_string(geneColumnChimp.at(i));
				tempStore.humandeStatsCount = std::to_string(0);
				tempStore.gorilladeStatsCount = std::to_string(0);
				tempStore.rhesusdeStatsCount = std::to_string(0);
				tempStore.marmosetdeStatsCount = std::to_string(0);
				tempStore.deStatsColor = clusterListChimp.at(i).getColor().name().toStdString();
				_expressionCounts.insert(
					std::pair<std::string, SpeciesStorage>(clusterListChimp.at(i).getName().toStdString(), tempStore));
			}
		}
		for (int i = 0; i < clusterListGorilla.size(); i++)
		{
			auto deStatsName = clusterListGorilla.at(i).getName().toStdString();

			std::map<std::string, SpeciesStorage>::iterator it = _expressionCounts.find(deStatsName);
			if (it != _expressionCounts.end())
			{
				it->second.gorilladeStatsCount = std::to_string(geneColumnGorilla.at(i));
			}
			else
			{
				SpeciesStorage tempStore;
				tempStore.clusterName = clusterListGorilla.at(i).getName().toStdString();
				tempStore.gorilladeStatsCount = std::to_string(geneColumnGorilla.at(i));
				tempStore.humandeStatsCount = std::to_string(0);
				tempStore.chimpdeStatsCount = std::to_string(0);
				tempStore.rhesusdeStatsCount = std::to_string(0);
				tempStore.marmosetdeStatsCount = std::to_string(0);
				tempStore.deStatsColor = clusterListGorilla.at(i).getColor().name().toStdString();
				_expressionCounts.insert(std::pair<std::string, SpeciesStorage>(
					clusterListGorilla.at(i).getName().toStdString(), tempStore));
			}
		}
		for (int i = 0; i < clusterListRhesus.size(); i++)
		{
			auto deStatsName = clusterListRhesus.at(i).getName().toStdString();

			std::map<std::string, SpeciesStorage>::iterator it = _expressionCounts.find(deStatsName);
			if (it != _expressionCounts.end())
			{
				it->second.rhesusdeStatsCount = std::to_string(geneColumnRhesus.at(i));
			}
			else
			{
				SpeciesStorage tempStore;
				tempStore.clusterName = clusterListRhesus.at(i).getName().toStdString();
				tempStore.rhesusdeStatsCount = std::to_string(geneColumnRhesus.at(i));
				tempStore.humandeStatsCount = std::to_string(0);
				tempStore.gorilladeStatsCount = std::to_string(0);
				tempStore.chimpdeStatsCount = std::to_string(0);
				tempStore.marmosetdeStatsCount = std::to_string(0);
				tempStore.deStatsColor = clusterListRhesus.at(i).getColor().name().toStdString();
				_expressionCounts.insert(
					std::pair<std::string, SpeciesStorage>(clusterListRhesus.at(i).getName().toStdString(), tempStore));
			}
		}
		for (int i = 0; i < clusterListMarmoset.size(); i++)
		{
			auto deStatsName = clusterListMarmoset.at(i).getName().toStdString();

			std::map<std::string, SpeciesStorage>::iterator it = _expressionCounts.find(deStatsName);
			if (it != _expressionCounts.end())
			{
				it->second.marmosetdeStatsCount = std::to_string(geneColumnMarmoset.at(i));
			}
			else
			{
				SpeciesStorage tempStore;
				tempStore.clusterName = clusterListMarmoset.at(i).getName().toStdString();
				tempStore.marmosetdeStatsCount = std::to_string(geneColumnMarmoset.at(i));
				tempStore.humandeStatsCount = std::to_string(0);
				tempStore.gorilladeStatsCount = std::to_string(0);
				tempStore.rhesusdeStatsCount = std::to_string(0);
				tempStore.chimpdeStatsCount = std::to_string(0);
				tempStore.deStatsColor = clusterListMarmoset.at(i).getColor().name().toStdString();
				_expressionCounts.insert(std::pair<std::string, SpeciesStorage>(
					clusterListMarmoset.at(i).getName().toStdString(), tempStore));
			}
		}
		std::string humanComparisonflag = "hide";
		if (_radioButtonforHumandifferentialExpression.isChecked())
		{
			humanComparisonflag = "show";
		}
		else
		{
			humanComparisonflag = "hide";
		}

		std::string humanComparisonAbsoluteValuesflag = "hide";

		// Keep the payload keys in sync with the chart's expected data and info fields.
		std::string jsonData = "[{";
		jsonData += '"';
		jsonData += "data";
		jsonData += '"';
		jsonData += ":";
		jsonData += '[';
		for (auto ittr = _expressionCounts.rbegin(); ittr != _expressionCounts.rend(); ++ittr)
		{

			jsonData += "{";

			jsonData += '"';
			jsonData += "clusterName";
			jsonData += '"';
			jsonData += ":";
			jsonData += '"';
			jsonData += ittr->second.clusterName;
			jsonData += '"';
			jsonData += ",";
			jsonData += '"';
			jsonData += "species1ClusterCount";
			jsonData += '"';
			jsonData += ":";
			if (humanComparisonflag == "show")
			{
				float result = std::stof(ittr->second.humandeStatsCount) - std::stof(ittr->second.humandeStatsCount);

				{
					jsonData += std::to_string(result);
				}
			}
			else
			{
				jsonData += ittr->second.humandeStatsCount;
			}

			jsonData += ",";
			jsonData += '"';
			jsonData += "species2ClusterCount";
			jsonData += '"';
			jsonData += ":";
			if (humanComparisonflag == "show")
			{
				float result = std::stof(ittr->second.humandeStatsCount) - std::stof(ittr->second.chimpdeStatsCount);
				{
					jsonData += std::to_string(result);
				}
			}
			else
			{
				jsonData += ittr->second.chimpdeStatsCount;
			}

			jsonData += ",";
			jsonData += '"';
			jsonData += "species3ClusterCount";
			jsonData += '"';
			jsonData += ":";
			if (humanComparisonflag == "show")
			{
				float result = std::stof(ittr->second.humandeStatsCount) - std::stof(ittr->second.gorilladeStatsCount);
				{
					jsonData += std::to_string(result);
				}
			}
			else
			{
				jsonData += ittr->second.gorilladeStatsCount;
			}

			jsonData += ",";
			jsonData += '"';
			jsonData += "species4ClusterCount";
			jsonData += '"';
			jsonData += ":";
			if (humanComparisonflag == "show")
			{
				float result = std::stof(ittr->second.humandeStatsCount) - std::stof(ittr->second.rhesusdeStatsCount);
				{
					jsonData += std::to_string(result);
				}
			}
			else
			{
				jsonData += ittr->second.rhesusdeStatsCount;
			}

			jsonData += ",";
			jsonData += '"';
			jsonData += "species5ClusterCount";
			jsonData += '"';
			jsonData += ":";
			if (humanComparisonflag == "show")
			{
				float result = std::stof(ittr->second.humandeStatsCount) - std::stof(ittr->second.marmosetdeStatsCount);
				{
					jsonData += std::to_string(result);
				}
			}
			else
			{
				jsonData += ittr->second.marmosetdeStatsCount;
			}
			jsonData += ",";
			jsonData += '"';
			jsonData += "clusterColor";
			jsonData += '"';
			jsonData += ":";
			jsonData += '"';
			jsonData += ittr->second.deStatsColor;
			jsonData += '"';
			jsonData += '}';
			jsonData += ",";
		}
		jsonData.pop_back();
		jsonData += "],";
		jsonData += '"';
		jsonData += "info";
		jsonData += '"';
		jsonData += ":[{";
		jsonData += '"';
		jsonData += "species1Name";
		jsonData += '"';
		jsonData += ":";
		jsonData += '"';
		jsonData += "human";
		jsonData += '"';
		jsonData += ",";
		jsonData += '"';
		jsonData += "species2Name";
		jsonData += '"';
		jsonData += ":";
		jsonData += '"';
		jsonData += "chimp";
		jsonData += '"';
		jsonData += ",";
		jsonData += '"';
		jsonData += "species3Name";
		jsonData += '"';
		jsonData += ":";
		jsonData += '"';
		jsonData += "gorilla";
		jsonData += '"';
		jsonData += ",";
		jsonData += '"';
		jsonData += "species4Name";
		jsonData += '"';
		jsonData += ":";
		jsonData += '"';
		jsonData += "rhesus";
		jsonData += '"';
		jsonData += ",";
		jsonData += '"';
		jsonData += "species5Name";
		jsonData += '"';
		jsonData += ":";
		jsonData += '"';
		jsonData += "marmoset";
		jsonData += '"';
		jsonData += ",";
		jsonData += '"';
		jsonData += "geneName";
		jsonData += '"';
		jsonData += ":";
		jsonData += '"';
		jsonData += _geneNameAction.getString().toStdString();
		jsonData += '"';
		jsonData += ",";
		jsonData += '"';
		jsonData += "humanComparisonflag";
		jsonData += '"';
		jsonData += ":";
		jsonData += '"';
		jsonData += humanComparisonflag;
		jsonData += '"';
		jsonData += ",";
		jsonData += '"';
		jsonData += "humanComparisonAbsoluteValuesflag";
		jsonData += '"';
		jsonData += ":";
		jsonData += '"';
		jsonData += humanComparisonAbsoluteValuesflag;
		jsonData += '"';
		jsonData += "}";
		jsonData += "]}]";
		_plugin.getBarChartWidget().setData(jsonData);
	}
}

void SimianViewerMultExpCompOptionsAction::extractGeneDimensions(std::vector<QString>* geneNames,
																 std::vector<float>* geneColumn,
																 mv::Dataset<Points> deStatsDataset)

{
	auto it1 = std::find(geneNames->begin(), geneNames->end(), _geneNameAction.getString());
	if (it1 == geneNames->end())
	{
		deStatsDataset->extractDataForDimension(*geneColumn, 0); // name not in vector
		std::fill(geneColumn->begin(), geneColumn->end(), 0.0);
	}
	else
	{
		auto index = std::distance(geneNames->begin(), it1);
		deStatsDataset->extractDataForDimension(*geneColumn, index);
	}
}

SimianViewerMultExpCompOptionsAction::deStatsDataset1SelectionAction::Widget::Widget(
	QWidget* parent, deStatsDataset1SelectionAction* deStatsDataset1SelectAction)
	: WidgetActionWidget(parent, deStatsDataset1SelectAction)
{
	auto& SimianViewerMultExpCompOptionsAction = deStatsDataset1SelectAction->_SimianViewerMultExpCompOptionsAction;

	auto selectionExampledeStatsOptionLayout = new QFormLayout();
	selectionExampledeStatsOptionLayout->setContentsMargins(0, 0, 0, 0);

	selectionExampledeStatsOptionLayout->addRow(
		SimianViewerMultExpCompOptionsAction._neighborhoodAction.createLabelWidget(this),
		SimianViewerMultExpCompOptionsAction._neighborhoodAction.createWidget(this));

	selectionExampledeStatsOptionLayout->addRow(
		SimianViewerMultExpCompOptionsAction._species1Name.createLabelWidget(this),
		SimianViewerMultExpCompOptionsAction._species1Name.createWidget(this));

	selectionExampledeStatsOptionLayout->addRow(
		SimianViewerMultExpCompOptionsAction._species2Name.createLabelWidget(this),
		SimianViewerMultExpCompOptionsAction._species2Name.createWidget(this));

	selectionExampledeStatsOptionLayout->addRow(
		SimianViewerMultExpCompOptionsAction._selectedCrossspeciescluster.createLabelWidget(this),
		SimianViewerMultExpCompOptionsAction._selectedCrossspeciescluster.createWidget(this));

	selectionExampledeStatsOptionLayout->addRow(
		SimianViewerMultExpCompOptionsAction._geneNameAction.createLabelWidget(this),
		SimianViewerMultExpCompOptionsAction._geneNameAction.createWidget(this));

	auto selectiondeStats1Widget = SimianViewerMultExpCompOptionsAction._deStatsDataset1Action.createWidget(this);
	selectiondeStats1Widget->findChild<QComboBox*>("ComboBox")->setSizeAdjustPolicy(QComboBox::AdjustToContents);
	auto selectiondeStats2Widget = SimianViewerMultExpCompOptionsAction._deStatsDataset2Action.createWidget(this);
	selectiondeStats2Widget->findChild<QComboBox*>("ComboBox")->setSizeAdjustPolicy(QComboBox::AdjustToContents);
	selectionExampledeStatsOptionLayout->addRow(
		SimianViewerMultExpCompOptionsAction._deStatsDataset1Action.createLabelWidget(this), selectiondeStats1Widget);

	selectionExampledeStatsOptionLayout->addRow(
		SimianViewerMultExpCompOptionsAction._deStatsDataset2Action.createLabelWidget(this), selectiondeStats2Widget);

	setLayout(selectionExampledeStatsOptionLayout);
}

inline SimianViewerMultExpCompOptionsAction::deStatsDataset1SelectionAction::deStatsDataset1SelectionAction(
	SimianViewerMultExpCompOptionsAction& SimianViewerMultExpCompOptionsAction)
	: WidgetAction(nullptr, "deStatsDataset1SelectionAction"),
	  _SimianViewerMultExpCompOptionsAction(SimianViewerMultExpCompOptionsAction)
{
	setText("Options");
	setIcon(mv::util::StyledIcon("database"));
}

void SimianViewerMultExpCompOptionsAction::initLoader()
{

	updateData();
	_plugin.getBarChartWidget().setSpecies1(_species1Name.getString());
	_plugin.getBarChartWidget().setSpecies2(_species2Name.getString());
}

void SimianViewerMultExpCompOptionsAction::fromVariantMap(const QVariantMap& variantMap)
{
	WidgetAction::fromVariantMap(variantMap);

	_deStatsDataset1Action.fromParentVariantMap(variantMap);
	_deStatsDataset2Action.fromParentVariantMap(variantMap);
	_geneNameAction.fromParentVariantMap(variantMap);
	_neighborhoodAction.fromParentVariantMap(variantMap);
	_selectedCrossspeciescluster.fromParentVariantMap(variantMap);
	_species1Name.fromParentVariantMap(variantMap);
	_species2Name.fromParentVariantMap(variantMap);
	_selectionColorAction.fromParentVariantMap(variantMap);
	initLoader();
}

QVariantMap SimianViewerMultExpCompOptionsAction::toVariantMap() const
{
	QVariantMap variantMap = WidgetAction::toVariantMap();

	_deStatsDataset1Action.insertIntoVariantMap(variantMap);
	_deStatsDataset2Action.insertIntoVariantMap(variantMap);
	_neighborhoodAction.insertIntoVariantMap(variantMap);
	_geneNameAction.insertIntoVariantMap(variantMap);
	_selectedCrossspeciescluster.insertIntoVariantMap(variantMap);
	_species1Name.insertIntoVariantMap(variantMap);
	_species2Name.insertIntoVariantMap(variantMap);
	_selectionColorAction.insertIntoVariantMap(variantMap);
	return variantMap;
}
