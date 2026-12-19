class Solution(object):
    def addBinary(self, a, b):
        """
        :type a: str
        :type b: str
        :rtype: str
        """
        result = []
        i, j = len(a) - 1, len(b) - 1
        carry = 0
        
        # Loop until both strings are fully traversed and no carry remains
        while i >= 0 or j >= 0 or carry:
            total = carry
            
            if i >= 0:
                total += int(a[i])
                i -= 1
            if j >= 0:
                total += int(b[j])
                j -= 1
                
            # Update carry and append current binary digit (0 or 1)
            carry = total // 2
            result.append(str(total % 2))
            
        # Reconstruct the string in correct order
        return "".join(reversed(result))
