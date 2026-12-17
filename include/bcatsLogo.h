#ifndef _BCATS_LOGO_H_
#define _BCATS_LOGO_H_

// Imágenes del logo de BCATS para la pantalla del brain.
// src/bcatsLogo.cpp se genera a partir de los PNG del equipo.

#include "liblvgl/lvgl.h"

// Gato astronauta con la luna (isotipo), dorado.
const lv_image_dsc_t* bcatsCatImage();

// Logotipo "BCATS": B dorada y CATS en blanco.
const lv_image_dsc_t* bcatsWordmarkImage();

#endif // _BCATS_LOGO_H_
