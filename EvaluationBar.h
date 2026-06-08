#pragma once

#include "SceneObject.h"

class EvaluationBar : public SceneObject
{
public:
	~EvaluationBar() = default;
	EvaluationBar();

	void updateEvaluation(float val);
};