#include <math.h>
#include "cprocessing.h"

/*int IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y)
{
	float xmax = (area_center_x + area_width / 2); // max x value of rectangle
	float xmin = (area_center_x - area_width / 2); // min x value of rectangle
	float ymin = (area_center_y + area_height / 2); // max y value of rectangle
	float ymax = (area_center_y - area_height / 2); // min value of rectangle
	if (xmax >= click_x && click_x >= xmin) { // when cursor is within the x values of the rectangle
		if (ymax <= click_y && click_y <= ymin) { // when cursor is within the y values of the rectangle
			return 1;
		}
		else return 0;

	}
	else return 0;

}

int IsCircleClicked(float circle_center_x, float circle_center_y, float diameter, float click_x, float click_y)
{
	float distSq = (circle_center_x - click_x) * (circle_center_x - click_x) +
		(circle_center_y - click_y) * (circle_center_y - click_y); // the distance between the cursor and circle squared

	if (distSq < (diameter / 2) * (diameter / 2)) { // when the radius squared is less than the distance
		return 1;
	}
	else return 0;
}

int AreCirclesIntersecting(float c1_x, float c1_y, float r1, float c2_x, float c2_y, float r2)
{
	float distSq2 = (c1_x - c2_x) * (c1_x - c2_x) +
		(c1_y - c2_y) * (c1_y - c2_y); // distance of cursor to circle squared

	if (distSq2 < (r1+r2) * (r1+r2)) { // if distance squared is less than sum of radius squared, returns 1
		return 1;
	}
	else return 0;
}*/