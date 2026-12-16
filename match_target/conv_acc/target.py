"""heepmatch with conv_acc as a MATCH target: the X-HEEP host of Part A plus one ExecModule.

A sibling of match_target.xheep.XHeepCpu, not a subclass: MatchTarget is a per-class singleton.
"""
from match.target.target import MatchTarget
from match.transform.requant import MatchRequantRewriter

from ..xheep.memory import xheep_host_memories
from ..xheep.target import configure_xheep_host
from .module import ConvAcc


class XHeepConvAcc(MatchTarget):
    def __init__(self):
        super().__init__([ConvAcc()], name="xheep_conv_acc")
        configure_xheep_host(self)
        self.include_list = self.include_list + ["conv_acc_match"]
        self.init_funcs = self.init_funcs + ["conv_acc_match_init"]

    def network_transformations(self, opts):
        return [("requant", MatchRequantRewriter())]

    def host_memories(self):
        return xheep_host_memories()
