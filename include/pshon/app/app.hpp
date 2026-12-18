#pragma once

namespace pshon::app {

template<class Wait, class Poll, class Dispatch, class Frame>
void pump_once(Wait wait_first, Poll poll, Dispatch dispatch, Frame frame) {
    if (wait_first()) {
        do {
            if (!dispatch()) {
                return;
            }
        } while (poll());
    }
    frame();
}

}
