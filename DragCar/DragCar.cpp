#include <iostream>
#include <fstream>
#include <cmath>



//test if velocity works
bool TestVelocityUpdate()
{
	float v = 0.0;
	float acc = 5.0;
	float dt = 0.1;

	float expected = 0.5;
	float result = v + acc * dt;

	if ((result - expected < 0.0001) && (expected - result < 0.0001))
	{
		return true;   // test passed
	}
	else
	{
		return false;  // test failed
	}
}


//test if distance works

bool TestDistanceUpdate()
{
	float x = 0.0;
	float v = 5.0;
	float dt = 0.1;

	float expected = 0.5;
	float result = x + v * dt;

	if ((result - expected < 0.0001) && (expected - result < 0.0001))
	{
		return true;   // test passed
	}
	else
	{
		return false;  // test failed
	}
}


//run both tests
int RunTests()
{
	
	int passed = 0;

	if (TestVelocityUpdate()) 
	{
		passed++;
	}
	

	if (TestDistanceUpdate()) 
	{

		passed++;
	}

	return passed;
}




int main()
{
	//call results from tests
	int passed = RunTests();
	int total = 2;


	//constants
	const float g = 9.81; //gravity in m/s^2 
	const float c = 0.34; // drag coeff
	const float m = 1; //mass of car in kg
	const float r = 0.21; // roll res
	const float p = 1.2; //air density in kg/m^3
	const float a = 0.01; // area of front of car in m^2


	//variables
	float x = 0.0; // distance travelled
	float v = 0.0; // velocity
	float acc = 0.0; //acceleration
	float time = 0.0; // time
    float deltaTime = 0.01; //amount of time movement is captured
	float Ft = 0.0; //tractive force
	float Fd = 0.0; //drag firce

	
	//makes a file before sim
	std::ofstream file("results.csv");

	//sim
	while (true)
	{
		//stop tractive force after 6m travelled
		if (x <= 6.0)
		{
			Ft = 1.2 * (16.0 - x);
		}
		else
		{
			Ft = 0.0;
		}


		//drag force while moving
		if (v > 0.0)
		{
			Fd = (r * m * g) + (0.5 * c * p * a * v * v);
		}


		//acceleration calc 
		acc = (Ft - Fd) / m;



		//velocity and position calc 
		v = v + acc * deltaTime;
		
		if (v < 0)//prevents minus numbers
		{
			v = 0; 
		}

		//distance calc
		x = x + v * deltaTime;



		//post text each delta time
		std::cout << time << ", " << x << ", " << v << std::endl;

		//writes to open file
		file << time << ", " << x << ", " << v << "\n";

		if (v < 0.01 && time>0.5)
		{
			break;
		}

		time += deltaTime;

	}
	
	
	std::cout << "Tests passed: " << passed << "/" << total << "\n\n";
	
	
	return 0;
}

