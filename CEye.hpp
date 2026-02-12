#include "GC9A01.hpp"

class CEye 
{
public:
    typedef enum {
        SPI_INTERFACE_0,
        SPI_INTERFACE_1
    } SPI_Interface_ID;

    typedef enum {
        EYE_CENTRE,
        EYE_N,
        EYE_NE,
        EYE_E,
        EYE_SE,
        EYE_S,
        EYE_SW,
        EYE_W,
        EYE_NW,
    } Pupil_Position;

    CEye (SPI_Interface_ID if_id);
    void movePupil (Pupil_Position pos);

private:
    GC9A01 * m_pDisplay;

    u_int16_t m_xpos, m_ypos;
    Pupil_Position m_currentPosition;

    void drawPupil (u_int16_t centre_x, u_int16_t centre_y);
};