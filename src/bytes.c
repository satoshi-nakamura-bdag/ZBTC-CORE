#include "zbtc/bytes.h"

bool zbtc_bytes_view_is_valid(zbtc_bytes_view view)
{
    return view.length == 0U || view.data != NULL;
}
