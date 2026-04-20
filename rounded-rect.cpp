#include <string.h>
#include <math.h>
#include <vector>
#include <cstdlib>

#include "drivers/st7789/st7789.hpp"
#include "libraries/pico_graphics/pico_graphics.hpp"
#include "libraries/pico_vector/pico_vector.hpp"

using namespace pimoroni;


ST7789 st7789(240, 240, ROTATE_0, false, {PIMORONI_SPI_DEFAULT_INSTANCE, 17, SPI_DEFAULT_SCK, SPI_DEFAULT_MOSI, PIN_UNUSED, SPI_DEFAULT_MISO, 9});
PicoGraphics_PenRGB332 graphics(st7789.width, st7789.height, nullptr);
PicoVector vector(&graphics);

int main() {
  st7789.set_backlight(255);

  //Pen WHITE = graphics.create_pen(255, 255, 255);
  //Pen BLACK = graphics.create_pen(0, 0, 0);
  Pen BLUE  = graphics.create_pen(0,0,255);
  Pen GREEN  = graphics.create_pen(0,255,0);


  float angle = 0.0f;

  while(true) {
    graphics.set_pen(BLUE);
    graphics.clear();

    graphics.set_pen(GREEN);
    graphics.text("Servo Calibrator", Point(35, 0), 320);

    //pp_point_t outline[] = {{-128, -128}, {128, -128}, {128, 128}, {-128, 128}};
    //pp_point_t hole[]    = {{ -64,   64}, { 64,   64}, { 64, -64}, { -64, -64}};
    //pp_point_t r = {64,64};
    pp_point_t pointer[]    = {{ -80,   0}, { -70,   10}, { -70, 5}, { 0, 5}, { 0, -5}, { -70, -5}, { -70, -10}};

   
    pp_poly_t *poly = pp_poly_new();
    pp_poly_t *poly1 = pp_poly_new();
    pp_poly_t *poly2 = pp_poly_new();
    pp_poly_t *poly3 = pp_poly_new();

    


    pp_poly_merge(poly,ppp_arc((ppp_arc_def){0, 0, 100, 20, 20, 340}));
    pp_poly_merge(poly,ppp_circle((ppp_circle_def){0, 0, 5, 1}));

    for(int i = -3; i < 4; i++) {
      poly1=ppp_line((ppp_line_def){0 , -80, 0 , -100, 2});
      vector.rotate(poly1,{0,0},i*45);
      pp_poly_merge(poly, poly1); 
      //pp_poly_merge(poly,(vector.rotate(ppp_line((ppp_line_def){0 , -80, 0 , -100, 2}),{0,0},i*45))) ;      
    }

    pp_path_add_points(pp_poly_add_path(poly2), pointer, sizeof(pointer) / sizeof(pp_point_t));

    //pp_poly_merge(poly, poly2);


 
    vector.rotate(poly2, {0, 0}, angle);

    pp_poly_merge(poly, poly2);
    
    vector.translate(poly, {120, 120});

    

    vector.draw(poly);

    //pp_mat3_t t = pp_mat3_identity();
    //vector.text("Hello World", {0, 0}, &t);

    // update screen
    st7789.update(&graphics);

    //angle = 0.0f;
    angle += 1.0f;

    pp_poly_free(poly);
  }

    return 0;
}
