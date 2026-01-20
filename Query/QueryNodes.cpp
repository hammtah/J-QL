//
// Created by taha on 1/17/26.
//
#include "QueryNodes.h"
/****************FieldStep**************/
    FieldStep::FieldStep(std::string _id):id(_id){}

    NodeSet* FieldStep::apply(NodeSet* input)const {
        NodeSet* output = new NodeSet();
        if(input->empty()) return output;
        for (AstNode* node: *input) {
            //The FieldStep get elements just from objects, so we should extract the object from the node
            if ((node != nullptr) && (node->getObject() != nullptr)) {
                output->push_back(node->getObject()->getMember(id));
            }else {
                //error, cannot extract field from a non object
                output->push_back(nullptr);
            }
        }
        return output;
    }

/****************ArrayIndexStep**************/

    ArrayIndexStep::ArrayIndexStep(int _index):index(_index){}

    NodeSet* ArrayIndexStep::apply(NodeSet* input)const {
        NodeSet* output = new NodeSet();
        if(input->empty()) return output;
        for (AstNode* node: *input) {
            if (node->getArray() != nullptr)
                output->push_back(node->getArray()->getElement(index));
            else{}
            //error, cannot extract element from a non array
        }
        return output;
    }

/****************ArrayAllStep**************/
    NodeSet* ArrayAllStep::apply(NodeSet* input)const {
        NodeSet* output = new NodeSet();
        if(input->empty()) return output;
        for (AstNode* node: *input) {
            if (node->getArray() != nullptr) {
                auto elements = node->getArray()->getElements();
                for (auto e: elements) {
                    output->push_back(e);
                }
            }
            else{}
            //error, cannot extract element from a non array
        }
        return output;
    }

/****************ObjectIndexStep**************/
    ObjectIndexStep::ObjectIndexStep(std::string _key):key(_key){}
    NodeSet* ObjectIndexStep::apply(NodeSet* input)const {
        NodeSet* output = new NodeSet();
        if(input->empty()) return output;
        for (AstNode* node: *input) {
            //The FieldStep get elements just from objects, so we should extract the object from the node
            if (node->getObject() != nullptr) {
                //get the whole object if key is empty(select the parent object of the json file)
                if (key.empty()) {
                    output->push_back(node);
                }else {
                    output->push_back(node->getObject()->getMember(key));
                }
            }else {
                //error, cannot extract field from a non object
            }
        }
        return output;
    }

/****************Query**************/
    void Query::insert(Step* s) {
        steps.push_back(s);
    }
    //If the query is wrong, the result will be null
    //example: [0].nam => result = null (no field named 'nam')
    NodeSet* Query::apply(NodeSet* input) {
        NodeSet* output = input;
        if(steps.empty()) return new NodeSet();
        for (auto s: steps) {
        // Step* s = steps.front();
            output = s->apply(output);
        }
        return output;
    }
    //get the result of the last valid step(if the query is wrong the result will be the result of the valid part)
    //example: [0].nam => result = the elements of [0]
    NodeSet* Query::applyLastValid(NodeSet* input) {
        NodeSet* output = input;
        if(steps.empty()) return new NodeSet();
        for (auto s: steps) {
            auto a = s->apply(output);
            for (auto e: *a) {
                if (e != nullptr) {
                    output = a;
                    break;
                }
            }
        }
        return output;
    }