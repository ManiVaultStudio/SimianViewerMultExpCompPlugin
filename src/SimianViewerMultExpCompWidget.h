#pragma once

#include "widgets/WebWidget.h"
#include <QList>
#include <QString>

#include <string>

class SimianViewerMultExpCompWidget;

/** Receives WebChannel calls from JavaScript and forwards them to the view. */
class SimianViewerMultExpCompCommunicationObject : public mv::gui::WebCommunicationObject
{
	Q_OBJECT
public:
	SimianViewerMultExpCompCommunicationObject(SimianViewerMultExpCompWidget* parent);

signals:
	void qt_setData(QString data);
	void qt_setSpecies1(QString species1);
	void qt_setSpecies2(QString species2);
	void qt_setSelectedCrossspeciescluster(QString data);
	void qt_addAvailableData(QString name);
	void qt_updateSelectionColor(QString data);

public slots:
	void js_passSelectionSpecies1ToQt(QString data);
	void js_passSelectionSpecies2ToQt(QString data);
	void js_crossspeciesclusterSelection(QString data);

private:
	SimianViewerMultExpCompWidget* _parent;
};

/** Web-backed chart widget with a small queue for data sent before page load. */
class SimianViewerMultExpCompWidget : public mv::gui::WebWidget
{
	Q_OBJECT
public:
	SimianViewerMultExpCompWidget();
	~SimianViewerMultExpCompWidget() override;

	void addDataOption(const QString option);
	void setData(std::string visDataContent);
	void setSpecies1(QString species1);
	void setSpecies2(QString species2);
	void setSelectedCrossspeciescluster(QString visDataContent);
	void updateSelectionColor(QString visColorContent);

signals:
	void widgetInitialized();
	void passSelectionSpecies1ToQt(std::string selectedIDs);
	void passSelectionSpecies2ToQt(std::string selectedIDs);
	void crossspeciesclusterSelection(std::string selectedIDs);

public:
	void js_passSelectionSpecies1ToQt(std::string selectedIDs);
	void js_passSelectionSpecies2ToQt(std::string selectedIDs);
	void js_crossspeciesclusterSelection(std::string selectedIDs);

private slots:
	void initWebPage() override;

private:
	SimianViewerMultExpCompCommunicationObject* _communicationObject;

	/** Whether the web view has loaded and JavaScript functions are ready. */
	bool loaded;
	/** Data options queued until the web view finishes loading. */
	QList<QString> dataOptionBuffer;
};
