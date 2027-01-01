#include "house_objects.h"
/* Prop anchors share the renderer's original MAPS coordinates. Bathroom fixture
 * and pool water are already in TERRAIN, so they need only interaction bounds.
 * Menu entries are STRINGS 399..416. */
const HouseObject house_objects[]={
 {13333,145,119,"Cama",{400}}, {13335,177,106,"Cama",{400}}, {13337,207,92,"Cama",{400}},
 {13349,250,151,"Sofá",{399}}, {13348,282,169,"Sofá",{399}},
 {13321,346,148,"Mesa / Cozinha",{412,408}},
 {13357,157,207,"Academia",{407}}, {13358,180,215,"Academia",{407}},
 {13363,64,359,"Confessionário",{413}}, {13340,330,232,"Espreguiçadeira",{399}},
 {13338,352,222,"Banco",{399}}, {13344,309,212,"Banco",{399}},
 {13344,283,226,"Banco",{399}}, {13359,457,270,"Piscina",{415,416}},
 {13356,301,156,"Vassoura",{401,402,403,404,405,406}},
 {13331,378,125,"Frigobar",{412,414}},
 {-1,243,79,"Banheiro",{411,410,409}}, {-1,400,220,"Piscina",{415,416}}
};
const int house_objects_count=sizeof house_objects/sizeof house_objects[0];
