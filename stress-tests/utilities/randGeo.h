#pragma once

pair<double, double> randIntPt(int lim) {
	return {double(rand()%(lim*2) - lim), double(rand()%(lim*2)-lim)};
}
