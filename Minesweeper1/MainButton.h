#pragma once
#include <QPushButton>
#include <QPixmap>
class MainButton : public QPushButton
{
	Q_OBJECT
public:
	enum State {
		Playing,
		Successed,
		Failed
	};
	explicit MainButton(QWidget* parent = nullptr);
	void setState(State state);
protected:
	void paintEvent(QPaintEvent* ev) override;
private:
	State m_state;
	QPixmap pix_playing;
	QPixmap pix_successed;
	QPixmap pix_failed;
};