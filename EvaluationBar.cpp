#include "EvaluationBar.h"
#include <cmath>

EvaluationBar::EvaluationBar() : SceneObject(Constants::EVALUATION_BAR_OFFSET_X, Constants::EVALUATION_BAR_OFFSET_Y, Constants::EVALUATION_BAR_WIDTH, Constants::EVALUATION_BAR_HEIGHT) {
	updateEvaluation(50.0f);
}

void EvaluationBar::updateEvaluation(float value) {
	int fillHeight = std::roundf((value / 100.0f) * Constants::EVALUATION_BAR_HEIGHT);

	if (fillHeight < 0) fillHeight = 0;
	if (fillHeight > Constants::EVALUATION_BAR_HEIGHT) fillHeight = Constants::EVALUATION_BAR_HEIGHT;


	for (int i = 0; i < Constants::EVALUATION_BAR_HEIGHT; i++) {

		int row = (Constants::EVALUATION_BAR_HEIGHT - 1) - i;

		if (i < fillHeight) {
			objectBuffer[row][0] = L'█';
		}
		else {
			objectBuffer[row][0] = L'▒';
		}
	}
}