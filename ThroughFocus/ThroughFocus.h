#ifndef ThroughFocus_H
#define ThroughFocus_H

#include <QtWidgets/QWidget>
#include "ui_ThroughFocus.h"
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>

#include "core.hpp"
#include "highgui.hpp"
#include <opencv2/opencv.hpp>

namespace Ui {
	class mQWidget;
}

class ThroughFocus : public QWidget
{
	Q_OBJECT

public:

	explicit ThroughFocus(QWidget *parent = Q_NULLPTR);
	~ThroughFocus();

public:
	QSystemTrayIcon *mSysTrayIcon = 0;
	QMenu *mMenu = NULL;;
	QAction *mShowMainAction = NULL;
	QAction *mUploadAction = NULL;
	QAction *mExitAppAction = NULL;

public:

	void Display_Result();
	void displayText(QString s);
	void get_Selection();

private slots :

//	void on_pushButton_Minimize_clicked();
//	void on_activatedSysTrayIcon(QSystemTrayIcon::ActivationReason reason);
//	void on_showMainAction();
//	void on_exitAppAction();
	void on_pushButton_Start_clicked();
	void on_pushButton_Manual_clicked();
	void on_pushButton_Save_clicked();
	void on_pushButton_open_clicked();
	void on_pushButton_Diagram_clicked();
	void on_pushButton_Test_All_clicked();
	void on_pushButton_MTF_csv_clicked();
	void on_pushButton_Cpk_clicked();

	

	
private:
	Ui::mQWidget *ui;
	cv::Mat image, img2, img3, dst;

};

#endif 


// 定义规格类型枚举
enum class SpecType {
	TWO_SIDED,      // 双侧规格 (USL & LSL)
	ONE_SIDED_LSL,  // 单侧下限 (Only LSL)
	ONE_SIDED_USL   // 单侧上限 (Only USL)
};

class CpkCalculator {

public:

	std::vector<double> data;
	double mean;
	double stdDev;
	double dataCpk;

	void calculateStats() {
		if (data.size() < 2) {
			throw std::invalid_argument("至少需要 2 个数据点才能计算标准差！");
		}
		// 计算均值
		double sum = 0.0;
		for (double val : data) sum += val;
		mean = sum / data.size();

		// 计算样本标准差 (n-1)
		double sumSqDiff = 0.0;
		for (double val : data) {
			double diff = val - mean;
			sumSqDiff += diff * diff;
		}
		stdDev = std::sqrt(sumSqDiff / (data.size() - 1));
	}

	double getMean() const { return mean; }
	double getStdDev() const { return stdDev; }

	// 核心：计算 Cpk
	double calculateCpk(double USL, double LSL) const {

		if (USL <= LSL) {
			throw std::invalid_argument("规格上限 (USL) 必须大于规格下限 (LSL)！");
		}

		double mean = getMean();
		double stdDev = getStdDev();

		// 如果标准差为 0，说明所有数据完全一样，此时无法计算 Cpk
		if (stdDev < std::numeric_limits<double>::epsilon()) {
			if (mean >= LSL && mean <= USL) {
				return std::numeric_limits<double>::infinity(); // 完美居中且无波动
			}
			else {
				return 0.0; // 数据超出规格，但无波动
			}
		}

		double cpu = (USL - mean) / (3.0 * stdDev); // 上限能力指数
		double cpl = (mean - LSL) / (3.0 * stdDev); // 下限能力指数
		return std::min(cpu, cpl);
	}
};
