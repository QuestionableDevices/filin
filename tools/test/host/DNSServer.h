#pragma once
struct DNSServer{bool on=false;template<class...A>void start(A...){on=true;}void stop(){on=false;}void processNextRequest(){}};
