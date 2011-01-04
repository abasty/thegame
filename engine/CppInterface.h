/*
 * CppInterface.h
 *
 *  Created on: 4 janv. 2011
 *      Author: alain
 *      From: http://www.codeguru.com/cpp/cpp/cpp_mfc/oop/article.php/c9989
 */

#ifndef CPPINTERFACE_H_
#define CPPINTERFACE_H_

#define Interface class

#define DeclareInterface(name) Interface name { \
          public: \
          virtual ~name() {}

#define DeclareBasedInterface(name, base) class name : \
        public base { \
           public: \
           virtual ~name() {}

#define EndInterface };

#define implements public


#endif /* CPPINTERFACE_H_ */
