pragma Strict
import TestTypes

EnumSizeHolder {
    id: root

    property EnumSizeHolder other: EnumSizeHolder {}

    // Scope object lookups
    function scopeSmall(): int { return small }
    function scopeBig(): int { return big }

    // Object lookups
    function objectSmall(): int { return root.other.small }
    function objectBig(): int { return root.other.big }

    // Value type lookups
    function valueSmall(): int { return gadget.small }
    function valueBig(): int { return gadget.big }

    // Enum value lookups, compared with properties
    function enumSmall(): int { return EnumSizeHolder.SmallMinusOne }
    function enumBig(): int { return EnumSizeHolder.BigMinusTwo }
    function compareSmall(): bool { return root.other.small === EnumSizeHolder.SmallMinusOne }
    function compareBig(): bool { return root.other.big === EnumSizeHolder.BigMinusTwo }

    // Arithmetic
    function smallPlusHalf(): double { return root.other.small + 0.5 }
}
