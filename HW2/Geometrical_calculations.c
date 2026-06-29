#include <math.h>
#include <stdio.h>

int main() {
    const double PI = 3.14159265358979323846;
    int shape;
    scanf("%d", &shape);

    if (shape==1) {
        float side;
        scanf("%f", &side); //do not intput as .2lf; results in bug.
        printf("Perimeter: %.2lf\n", side*4);  
        printf("Area: %.2lf\n", side*side); //.2lf outputs a float number with 2 decimal points
        } 

    else if (shape==2) {
        float width, length;
        scanf("%f %f", &width, &length);
        printf("Perimeter: %.2lf\n", 2*(width+length));
        printf("Area: %.2lf\n", width*length);
        }
    else if (shape==3) {
        double radius;
        scanf("%lf", &radius);
        printf("Perimeter: %.2lf\n", radius*2*PI);
        printf("Area: %.2lf\n", radius*radius*PI
        );
        }

    else if (shape==4){
        double a, b, c;
        scanf("%lf %lf %lf", &a, &b, &c);
        printf("Perimeter: %.2lf\n", a+b+c);

        double area;
        double p = (a+b+c)/2; //half of perimeter
        area = sqrt(p*(p-a)*(p-b)*(p-c));
        printf("Area: %.2lf\n", area);

        double temp; //created for switching variables
        if (c<a){
            temp = a;
            a = c;
            c = temp;
        }
        if (c<b){
            temp = b;
            b = c;
            c = temp;
        }


         
        if ((a*a + b*b)>c*c){
            printf("Type: Acute");
        }
        else if((a*a + b*b)<c*c){
            printf("Type: Obtuse");
        }
        else{
            printf("Type: Right");
        }

    }
    return 0;
}